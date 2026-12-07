// =============================================================================
// Image Face — transfer spike, phone side (PebbleKit JS)
// =============================================================================
//
// What this file is
//   The phone half of a throwaway diagnostic face (see src/c/main.c for the
//   question it answers). It generates a synthetic test chart in plain
//   JavaScript and streams it to the watch over AppMessage. PebbleKit JS has
//   no canvas, so a real photo would have to be decoded and dithered on the
//   settings page instead; this spike deliberately avoids photos, canvas and
//   network access so only the transfer itself is measured.
//
// Protocol (keys declared in package.json -> pebble.messageKeys)
//   on 'ready'     send JsReady so the watch knows JS is running
//   on request     watch sends ReqBpp, ReqW, ReqH, ReqChunk
//   reply          header {ImgW, ImgH, ImgBpp, ImgTotal, [ImgPalette]}, then
//                  {ChunkOffset, ChunkData} chunks, strictly one at a time
//
// Pixel formats
//   4bpp: 16-colour palette + packed indices, LEFT pixel in the HIGH nibble.
//         The watch checks this on screen and fixes it if the firmware
//         disagrees (Pebble does not document the order).
//   8bpp: one GColor8 (argb2222) byte per pixel.
//
// Requests are validated before anything is sent: only the two target screen
// sizes, 4 or 8 bpp, and a whole-number chunk size of at least 256 bytes.
// =============================================================================

// GColor8 = 0b AA RR GG BB, alpha 11 = opaque
// Each colour channel has 2 bits (0, 85, 170, 255), the 64-colour Pebble palette.
var PAL = [
  0xC0, // 0 black
  0xF0, // 1 red   (nibble-order probe, left pixel)
  0xC3, // 2 blue  (nibble-order probe, right pixel)
  0xCC, // 3 green
  0xFC, // 4 yellow (edge ring)
  0xCF, // 5 cyan
  0xF3, // 6 magenta
  0xFF, // 7 white (grid)
  0xC1, 0xC2, 0xC3, 0xC7, 0xCB, 0xCF, 0xDF, 0xEF // 8..15 blue->cyan->light ramp
];

// Palette index of the test chart at pixel (x, y) on a w x h screen.
// Each element exposes one kind of bug when it looks wrong on the watch:
//   probe pair  red then blue at the centre: nibble order (read back by the watch)
//   yellow rim  3 px band at the edge of the inscribed circle: clipping, and on
//               gabbro whether the round screen shows the whole circle
//   white grid  a line every 52 px (260 / 5): bent or broken lines = stride error
//   bands       12 px concentric rings through the 8-step ramp: palette/packing errors
// The probe x is even ((w >> 1) & ~1) so both probe pixels share one 4bpp byte.
function indexAt(x, y, w, h) {
  var cx = (w >> 1) & ~1, cy = h >> 1;
  if (y === cy && x === cx) return 1;      // probe pixel pair at screen centre
  if (y === cy && x === cx + 1) return 2;
  var dx = x - w / 2, dy = y - h / 2;
  var d = Math.sqrt(dx * dx + dy * dy);
  if (d >= w / 2 - 3) return 4;            // yellow rim: shows clipping / stride errors
  if (x % 52 === 0 || y % 52 === 0) return 7; // grid: skew shows up as bent lines
  return 8 + (Math.floor(d / 12) % 8);     // concentric bands through the ramp
}

// Build the whole image as a flat byte array in wire format.
// tight = bytes per row with no padding: ceil(w / 2) for 4bpp, w for 8bpp.
// Returns { tight, total, buf } where total = tight * h.
function build(w, h, bpp) {
  var tight = bpp === 4 ? (w + 1) >> 1 : w;
  var total = tight * h;
  var buf = new Array(total);
  var i;
  for (i = 0; i < total; i++) buf[i] = 0;
  for (var y = 0; y < h; y++) {
    for (var x = 0; x < w; x++) {
      var idx = indexAt(x, y, w, h);
      if (bpp === 4) {
        buf[y * tight + (x >> 1)] |= (x & 1) ? idx : (idx << 4);
      } else {
        buf[y * tight + x] = PAL[idx];
      }
    }
  }
  return { tight: tight, total: total, buf: buf };
}

// Send msgs[i], then the next one only after the watch acknowledges it:
// one message in flight at a time is the reliable pattern for AppMessage.
// A NACK (usually a busy inbox) is retried up to 5 times, 150 ms apart; after
// that the transfer stops and the watch's 20 s watchdog reports a timeout.
function sendQueue(msgs, i, tries) {
  if (i >= msgs.length) { console.log('transfer complete'); return; }
  Pebble.sendAppMessage(msgs[i], function () {
    sendQueue(msgs, i + 1, 0);
  }, function () {
    if (tries < 5) {
      console.log('nack on message ' + i + ', retry ' + (tries + 1));
      setTimeout(function () { sendQueue(msgs, i, tries + 1); }, 150);
    } else {
      console.log('giving up on message ' + i);
    }
  });
}

// Build the test image and queue the header plus every chunk.
// The chunk size comes from the watch (its inbox size less headroom) and is
// clamped to 256..8000 bytes: 256 keeps the message count sane if the watch
// asks for less, and 8000 stays under the 8,200-byte inbox the emulators reported.
function sendImage(w, h, bpp, chunk) {
  chunk = Math.max(256, Math.min(chunk || 1000, 8000));
  var img = build(w, h, bpp);
  var msgs = [];
  var hdr = { ImgW: w, ImgH: h, ImgBpp: bpp, ImgTotal: img.total };
  if (bpp === 4) hdr.ImgPalette = PAL.slice(0, 16);
  msgs.push(hdr);
  for (var off = 0; off < img.total; off += chunk) {
    msgs.push({ ChunkOffset: off, ChunkData: img.buf.slice(off, Math.min(off + chunk, img.total)) });
  }
  console.log('sending ' + w + 'x' + h + ' ' + bpp + 'bpp, ' + img.total + ' bytes in ' + (msgs.length - 1) + ' chunks of ' + chunk);
  sendQueue(msgs, 0, 0);
}

// Tell the watch that PebbleKit JS is running; the watch then sends its request.
Pebble.addEventListener('ready', function () {
  Pebble.sendAppMessage({ JsReady: 1 });
});

// A request from the watch (any message carrying ReqBpp) starts a transfer.
Pebble.addEventListener('appmessage', function (e) {
  var p = e.payload;
  if (p.ReqBpp === undefined) return;
  // This spike supports only the two full-screen target geometries.
  var knownSize = (p.ReqW === 200 && p.ReqH === 228) ||
                  (p.ReqW === 260 && p.ReqH === 260);
  if (!knownSize || (p.ReqBpp !== 4 && p.ReqBpp !== 8) ||
      typeof p.ReqChunk !== 'number' || p.ReqChunk < 256 ||
      p.ReqChunk !== Math.floor(p.ReqChunk) || !isFinite(p.ReqChunk)) {
    console.log('ignoring invalid image request');
    return;
  }
  sendImage(p.ReqW, p.ReqH, p.ReqBpp, p.ReqChunk);
});
