// =============================================================================
// Image Face — transfer spike, watch side (emery + gabbro only)
// =============================================================================
//
// What this file is
//   A throwaway diagnostic watchface. It is NOT the Image Face product (a photo
//   background with a large time and a few info lines; see PROJECT_CONTEXT.md).
//   It answers one engineering question before that face is designed:
//     can the phone stream a full-screen image into watch RAM over AppMessage,
//     how much app heap is left afterwards, and how long does it take?
//
// How it fits together
//   src/pkjs/index.js (phone) generates a synthetic test chart, so no photo,
//   canvas or network is involved. This file requests the chart, receives it in
//   chunks into a GBitmap, draws it full screen and overlays a 2–3 line report
//   plus the time. Shaking the wrist toggles 4bpp <-> 8bpp and fetches again.
//
// Message flow (keys are declared in package.json -> pebble.messageKeys)
//   phone -> watch  JsReady                          PebbleKit JS has started
//   watch -> phone  ReqBpp, ReqW, ReqH, ReqChunk     format, screen size, max chunk
//   phone -> watch  ImgW, ImgH, ImgBpp, ImgTotal,    header (palette only for 4bpp)
//                   [ImgPalette]
//   phone -> watch  ChunkOffset, ChunkData           one chunk in flight at a time
//
// Wire format
//   4bpp: 16-colour palette (16 GColor8 bytes) + packed indices, LEFT pixel in
//         the HIGH nibble, ceil(w/2) bytes per row with no padding.
//   8bpp: one GColor8 (argb2222) byte per pixel, w bytes per row.
//   The wire row size ("tight") is not the bitmap's stride; rows are re-spaced
//   on copy.
//
// Report shown on screen (see build_report)
//   "4bpp 33KB 2.31s"        format, payload size, request -> last chunk time
//   "free 61K>27K>27K"       free heap: before request > after alloc > after transfer
//   "inbox 8200 nib hi ok"   AppMessage inbox size; 4-bit nibble-order result
//   (example numbers only; real readings are recorded in PROJECT_CONTEXT.md)
//
// Robustness (history in PROJECT_CONTEXT.md, "Known bugs"): the gabbro nibble
//   probe, the timer wrap, shake-during-transfer restarts, unchecked
//   header/chunk tuples and late packets after a timeout were fixed on
//   2026-12-07 with code from a review branch. Still open: there is no request
//   ID, so a packet delayed across a timeout cannot be told apart.
// =============================================================================
#include <pebble.h>

// Transfer state machine:
//   IDLE  waiting for the phone's JsReady
//   REQ   request sent, waiting for the header
//   RECV  header accepted and bitmap allocated, chunks arriving
//   READY whole image received and drawn
//   ERR   something failed; s_err says what (shown on screen)
typedef enum { ST_IDLE, ST_REQ, ST_RECV, ST_READY, ST_ERR } State;

static Window  *s_window;
static Layer   *s_canvas;       // one full-screen layer draws image, report and time
static GBitmap *s_img;          // the received image; NULL until a header arrives
static AppTimer *s_timeout;     // 20 s watchdog for a whole transfer
static State    s_state = ST_IDLE;
static int      s_bpp = 4;      // requested format; starts with the smaller 4bpp
static int      s_w, s_h;       // image size in pixels (from the header)
static uint32_t s_total, s_tight, s_got;  // total wire bytes, wire bytes per row, bytes received
static uint32_t s_t_req, s_t_done;        // ms timestamps: request sent, last chunk received
static int      s_free_before, s_free_alloc, s_free_done;  // heap_bytes_free() samples
static uint32_t s_inbox;        // AppMessage inbox size actually opened
static int      s_nib;          // 0 unknown, 1 high-nibble-first OK, -1 swapped (fixed)
static int      s_nib_tries;    // nibble probe attempts, capped at 3 per image
static const char *s_err = "";
static char     s_time[8];      // "HH:MM" or "H:MM" plus NUL

// Milliseconds since an arbitrary point, for timing a transfer. No modulo:
// an earlier "s % 100000" wrapped every ~27.8 h and showed a huge time for a
// transfer that spanned the wrap. The 32-bit result can still wrap, but
// unsigned subtraction of two close samples gives the right difference.
static uint32_t now_ms(void) {
  time_t s; uint16_t ms;
  time_ms(&s, &ms);
  // Unsigned subtraction of these samples handles wrap for short transfers.
  return (uint32_t)s * 1000u + ms;
}

// Release the received image (and, for 4bpp, its palette: the bitmap owns it).
static void free_image(void) {
  if (s_img) { gbitmap_destroy(s_img); s_img = NULL; }
}

// Enter the error state and show why. Cancels the watchdog and frees any
// half-received image, so nothing is left running or allocated.
static void fail(const char *why) {
  if (s_timeout) { app_timer_cancel(s_timeout); s_timeout = NULL; }
  free_image();
  s_state = ST_ERR;
  s_err = why;
  if (s_canvas) layer_mark_dirty(s_canvas);
}

// Watchdog: if the whole transfer has not finished in 20 s, give up.
static void timeout_cb(void *d) {
  s_timeout = NULL;
  if (s_state != ST_READY) fail("timeout (20s)");
}

// Ask the phone for a fresh image in the current format (s_bpp).
// The old image is freed first so the new allocation can reuse its memory;
// building the new one beside the old would need twice the heap.
// ReqChunk is the inbox size less 64 bytes of headroom for the dictionary
// header and the ChunkOffset tuple; the phone clamps it to 256..8000.
static void request_image(void) {
  if (!s_canvas || s_state == ST_REQ || s_state == ST_RECV) return;
  free_image();                       // free the old image BEFORE building the new one
  if (s_timeout) { app_timer_cancel(s_timeout); s_timeout = NULL; }
  s_state = ST_REQ; s_got = 0; s_nib = 0; s_nib_tries = 0;
  GRect b = layer_get_bounds(s_canvas);
  s_free_before = (int)heap_bytes_free();
  s_t_req = now_ms();

  DictionaryIterator *it;
  if (app_message_outbox_begin(&it) != APP_MSG_OK) { fail("outbox busy"); return; }
  dict_write_int32(it, MESSAGE_KEY_ReqBpp, s_bpp);
  dict_write_int32(it, MESSAGE_KEY_ReqW, b.size.w);
  dict_write_int32(it, MESSAGE_KEY_ReqH, b.size.h);
  dict_write_int32(it, MESSAGE_KEY_ReqChunk, (int32_t)s_inbox - 64);
  dict_write_end(it);
  if (app_message_outbox_send() != APP_MSG_OK) { fail("send failed"); return; }
  s_timeout = app_timer_register(20000, timeout_cb, NULL);   // 20,000 ms watchdog
  if (!s_timeout) { fail("timer alloc failed"); return; }
  layer_mark_dirty(s_canvas);
}

// Reads a 32-bit integer tuple into *out. Returns false (and leaves *out alone)
// when the tuple is missing or is not a 4-byte integer, so a malformed message
// is rejected instead of being dereferenced.
static bool tuple_uint32(Tuple *tuple, uint32_t *out) {
  if (!tuple || tuple->length != sizeof(uint32_t) ||
      (tuple->type != TUPLE_UINT && tuple->type != TUPLE_INT)) return false;
  *out = tuple->value->uint32;
  return true;
}

// All phone -> watch messages land here. Three kinds, told apart by key:
//   JsReady          the phone is up: start the first request
//   ImgW (+ others)  header: allocate the bitmap for the coming chunks
//   ChunkOffset/Data one slice of the image bytes
// Every field is validated: a header is only accepted while a request is
// pending (ST_REQ), must match this screen's size and bit depth, and chunks
// must arrive in order and fit inside the announced total.
static void inbox_received(DictionaryIterator *iter, void *ctx) {
  if (dict_find(iter, MESSAGE_KEY_JsReady)) {
    request_image();
    return;
  }

  Tuple *tw = dict_find(iter, MESSAGE_KEY_ImgW);
  if (tw && s_state == ST_REQ) {      // ---- header (only while a request is pending)
    uint32_t w, h, bpp, total;
    GRect bounds = layer_get_bounds(s_canvas);
    if (!tuple_uint32(tw, &w) ||
        !tuple_uint32(dict_find(iter, MESSAGE_KEY_ImgH), &h) ||
        !tuple_uint32(dict_find(iter, MESSAGE_KEY_ImgBpp), &bpp) ||
        !tuple_uint32(dict_find(iter, MESSAGE_KEY_ImgTotal), &total) ||
        w != (uint32_t)bounds.size.w || h != (uint32_t)bounds.size.h ||
        w == 0 || h == 0 || bpp != (uint32_t)s_bpp) {
      fail("invalid header");
      return;
    }
    // Wire rows are tightly packed (no padding): 2 px per byte at 4 bpp.
    uint32_t tight = (bpp == 4) ? (w + 1) / 2 : w;
    if (total != tight * h) { fail("invalid image size"); return; }
    s_w = (int)w; s_h = (int)h; s_total = total; s_tight = tight;
    s_got = 0;

    if (s_bpp == 4) {
      // 4bpp: copy the 16-entry palette to the heap and hand it to the bitmap
      // (free_on_destroy = true), so gbitmap_destroy() also frees it.
      Tuple *tp = dict_find(iter, MESSAGE_KEY_ImgPalette);
      GColor *pal = (tp && tp->type == TUPLE_BYTE_ARRAY && tp->length == 16) ? (GColor *)malloc(16) : NULL;
      if (!pal) { fail("palette alloc"); return; }
      memcpy(pal, tp->value->data, 16);
      s_img = gbitmap_create_blank_with_palette(GSize(s_w, s_h), GBitmapFormat4BitPalette, pal, true);
      if (!s_img) { free(pal); }
    } else {
      // 8bpp: one GColor8 byte per pixel. 260x260 needs ~66 KB of heap.
      s_img = gbitmap_create_blank(GSize(s_w, s_h), GBitmapFormat8Bit);
    }
    if (!s_img) { fail("bitmap alloc FAILED"); return; }
    if (gbitmap_get_bytes_per_row(s_img) < s_tight) { fail("invalid stride"); return; }
    s_free_alloc = (int)heap_bytes_free();
    s_state = ST_RECV;
    layer_mark_dirty(s_canvas);
    return;
  }

  Tuple *to = dict_find(iter, MESSAGE_KEY_ChunkOffset);   // ---- chunk
  Tuple *td = dict_find(iter, MESSAGE_KEY_ChunkData);
  if (to && td && s_img && s_state == ST_RECV) {
    uint32_t off;
    if (!tuple_uint32(to, &off) || off != s_got ||
        td->type != TUPLE_BYTE_ARRAY || td->length == 0 ||
        td->length > s_total - s_got) {
      fail("unexpected chunk");
      return;
    }
    uint8_t *dst = gbitmap_get_data(s_img);
    uint32_t stride = gbitmap_get_bytes_per_row(s_img);
    const uint8_t *src = td->value->data;
    // Copy byte by byte, re-spacing each wire row ("tight", no padding) onto
    // the bitmap's row stride, which may be wider.
    for (uint32_t i = 0; i < td->length; i++) {
      uint32_t o = off + i;
      uint32_t row = o / s_tight;
      dst[row * stride + (o - row * s_tight)] = src[i];
    }
    s_got += td->length;
    if (s_got == s_total) {
      s_t_done = now_ms();
      s_free_done = (int)heap_bytes_free();
      s_state = ST_READY;
      if (s_timeout) { app_timer_cancel(s_timeout); s_timeout = NULL; }
    }
    layer_mark_dirty(s_canvas);
  }
}

// A message arrived but could not be delivered (usually the inbox was full).
// Logged only; the 20 s watchdog turns a stalled transfer into an error.
static void inbox_dropped(AppMessageResult reason, void *ctx) {
  APP_LOG(APP_LOG_LEVEL_WARNING, "inbox dropped: %d", (int)reason);
}

// Draw white centred text with a black outline `px` pixels wide, so it stays
// readable over any part of the image. The outline is the same text drawn
// eight times, offset to each neighbouring position, before the white copy.
static void draw_outlined(GContext *ctx, const char *text, GFont font, GRect r, int px) {
  static const int8_t dx[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
  static const int8_t dy[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
  graphics_context_set_text_color(ctx, GColorBlack);
  for (int i = 0; i < 8; i++) {
    graphics_draw_text(ctx, text, font, GRect(r.origin.x + dx[i] * px, r.origin.y + dy[i] * px, r.size.w, r.size.h),
                       GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter, NULL);
  }
  graphics_context_set_text_color(ctx, GColorWhite);
  graphics_draw_text(ctx, text, font, r, GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter, NULL);
}

// Write the on-screen status/report for the current state into o (size n).
// snprintf bounds every write; the longest READY report is about 60 chars,
// well inside the 96-byte buffer in canvas_update.
static void build_report(char *o, size_t n) {
  switch (s_state) {
    case ST_IDLE:
      snprintf(o, n, "waiting for phone...");
      break;
    case ST_REQ:
      snprintf(o, n, "requesting %dbpp\ninbox %lu B", s_bpp, (unsigned long)s_inbox);
      break;
    case ST_RECV:
      snprintf(o, n, "receiving %lu%%\n%lu / %lu B", (unsigned long)(s_got * 100 / (s_total ? s_total : 1)),
               (unsigned long)s_got, (unsigned long)s_total);
      break;
    case ST_READY: {
      // Time as seconds with two decimals; heap in whole KB.
      uint32_t dt = s_t_done - s_t_req;
      const char *nib = (s_bpp != 4) ? "n/a" : (s_nib == 1 ? "hi ok" : (s_nib == -1 ? "lo (fixed)" : "?"));
      snprintf(o, n, "%dbpp %luKB %lu.%02lus\nfree %dK>%dK>%dK\ninbox %lu nib %s",
               s_bpp, (unsigned long)(s_total / 1024), (unsigned long)(dt / 1000), (unsigned long)((dt % 1000) / 10),
               s_free_before / 1024, s_free_alloc / 1024, s_free_done / 1024,
               (unsigned long)s_inbox, nib);
      break;
    }
    default:
      snprintf(o, n, "ERR: %s\nfree %dK", s_err, (int)heap_bytes_free() / 1024);
  }
}

// Draw everything: black background, the image once complete, the report near
// the top and the time below centre. Positions are for the spike only:
//   report box y = 36, 56 px tall (Gothic 14 Bold, up to 3 lines);
//   time   box y = 138, 50 px tall (Bitham 42 Bold), the "time below centre"
//   position of the first Image Face layout idea.
// On gabbro (260x260 round) both boxes sit well inside the circle.
static void canvas_update(Layer *layer, GContext *ctx) {
  GRect b = layer_get_bounds(layer);
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, b, 0, GCornerNone);

  if (s_img && s_state == ST_READY) {
    graphics_context_set_compositing_mode(ctx, GCompOpAssign);
    graphics_draw_bitmap_in_rect(ctx, s_img, b);

    // Nibble-order probe: the phone put RED at the centre pixel and BLUE right of it.
    // Read the frame buffer back; if they are swapped, swap every nibble and redraw.
    // Pebble does not document which nibble holds the left pixel of a 4-bit
    // palettized bitmap, so the spike measures it instead of assuming.
    // 0xF0 = GColor8 red, 0xC3 = GColor8 blue (argb2222, alpha 11 = opaque).
    // Known bug on gabbro: the round frame buffer has variable-length rows, so
    // indexing it with one bytes-per-row value reads the wrong pixel. The review
    // branch uses gbitmap_get_data_row_info() instead; emery (rectangular) is fine.
    if (s_bpp == 4 && s_nib == 0 && s_nib_tries < 3) {
      s_nib_tries++;
      GBitmap *fb = graphics_capture_frame_buffer(ctx);
      if (fb) {
        int cx = (b.size.w >> 1) & ~1, cy = b.size.h >> 1;   // even x: probe pair shares one byte
        GBitmapDataRowInfo row = gbitmap_get_data_row_info(fb, (uint16_t)cy);
        // Round framebuffers have a different width per row, so the pixel is
        // found through the row info, not a global bytes-per-row.
        uint8_t px = (row.data && cx >= row.min_x && cx <= row.max_x) ? row.data[cx] : 0;
        graphics_release_frame_buffer(ctx, fb);
        if (px == 0xF0) {
          s_nib = 1;
        } else if (px == 0xC3) {
          uint8_t *data = gbitmap_get_data(s_img);
          size_t len = (size_t)gbitmap_get_bytes_per_row(s_img) * (size_t)s_h;
          for (size_t i = 0; i < len; i++) data[i] = (uint8_t)((data[i] << 4) | (data[i] >> 4));
          s_nib = -1;
          layer_mark_dirty(layer);
        }
      }
    }
  }

  char rep[96];
  build_report(rep, sizeof(rep));
  draw_outlined(ctx, rep, fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD), GRect(0, 36, b.size.w, 56), 1);
  draw_outlined(ctx, s_time, fonts_get_system_font(FONT_KEY_BITHAM_42_BOLD), GRect(0, 138, b.size.w, 50), 2);
}

// Refresh the time string, following the watch's 12/24 h setting, and drop
// the leading zero in 12 h mode ("9:05", not "09:05").
static void update_time(void) {
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  strftime(s_time, sizeof(s_time), clock_is_24h_style() ? "%H:%M" : "%I:%M", t);
  if (!clock_is_24h_style() && s_time[0] == '0') memmove(s_time, s_time + 1, strlen(s_time));
  if (s_canvas) layer_mark_dirty(s_canvas);
}

static void tick_handler(struct tm *t, TimeUnits u) { update_time(); }

// Shake (wrist flick): switch format and fetch again. Watchfaces get no button
// or touch events, so shake is the only input. A shake during a transfer is
// ignored, so two transfers never interleave their chunks.
static void tap_handler(AccelAxisType axis, int32_t direction) {
  if (s_state == ST_IDLE || s_state == ST_REQ || s_state == ST_RECV) return;
  s_bpp = (s_bpp == 4) ? 8 : 4;       // shake between transfers, not during one
  request_image();
}

static void window_load(Window *w) {
  Layer *root = window_get_root_layer(w);
  s_canvas = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas, canvas_update);
  layer_add_child(root, s_canvas);
  update_time();
}

static void window_unload(Window *w) {
  layer_destroy(s_canvas);
  s_canvas = NULL;
}

// Open AppMessage with the largest inbox the firmware allows (chunks are sized
// from it), falling back to 4096 bytes if that fails. 4096 is a guess, not a
// measured safe size; the outbox only carries the small request (256 bytes).
// Then create the window and subscribe to the minute tick and to shakes; both
// are unsubscribed, and the image freed, when the face exits.
int main(void) {
  s_inbox = app_message_inbox_size_maximum();
  app_message_register_inbox_received(inbox_received);
  app_message_register_inbox_dropped(inbox_dropped);
  AppMessageResult open_result = app_message_open(s_inbox, 256);
  if (open_result != APP_MSG_OK) {
    s_inbox = 4096;
    open_result = app_message_open(s_inbox, 256);
  }
  s_window = window_create();
  window_set_background_color(s_window, GColorBlack);
  window_set_window_handlers(s_window, (WindowHandlers){ .load = window_load, .unload = window_unload });
  window_stack_push(s_window, true);
  if (open_result != APP_MSG_OK) fail("AppMessage open failed");
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  accel_tap_service_subscribe(tap_handler);
  app_event_loop();
  accel_tap_service_unsubscribe();
  tick_timer_service_unsubscribe();
  if (s_timeout) app_timer_cancel(s_timeout);
  free_image();
  window_destroy(s_window);
  return 0;
}
