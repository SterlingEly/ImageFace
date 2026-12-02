# Image Face project context

**Status:** experimental transfer spike; not a store watchface or photo product.
**Purpose:** measure whether a full frame can be transferred from PebbleKit JS
to watch RAM on emery (Pebble Time 2) and gabbro (Pebble Round 2), how much app
heap remains, and what timing the actual phone/watch combination produces.

## Provenance, credit and assets

Git records the Nov 1, 2026 prototype burst: [manifest](https://github.com/SterlingEly/ImageFace/commit/83815250b95a), [phone generator](https://github.com/SterlingEly/ImageFace/commit/2e31a9f5feb9), [watch receiver](https://github.com/SterlingEly/ImageFace/commit/5c45acf05e8a) and [first experiment README](https://github.com/SterlingEly/ImageFace/commit/42d8169cc8132e44020bcea222bd63758a698cc6). The manifest names Sterling
Ely as author. Original README states the first implementation was not built;
it does not establish originating discussion, a successful physical test, or a
release. Keep original implementation attribution intact; subsequent review/
documentation is not original authorship. The image pattern is generated from
source; there are no committed image assets or store copy.

## Rebuild and protocol

- `package.json` describes a native watchface at internal experiment version
  0.1.0, targets only emery and gabbro, and declares AppMessage keys.
- `wscript` is the Pebble Waf build and bundle entry point.
- `src/c/main.c` owns the display, request state, bitmap allocation, row copy,
  nibble probe, timer, tap and heap/timing report.
- `src/pkjs/index.js` synthesizes and packs the test pattern without Canvas or
  filesystem/photo access. Its blue bands reveal palette behavior; white grid
  catches incorrect row stride; yellow boundary exposes clipping. Central red
  and blue test pixels reveal nibble order.
- Phone sends `JsReady`; watch requests BPP, dimensions and max chunk. Phone
  sends a header (dimensions, format, total and optional 16-byte palette)
  followed by one chunk in flight at a time, each with offset and byte array.
  4bpp uses high-nibble-first on the wire and ceil(width/2) bytes per row, while
  8bpp uses one GColor8 (ARGB2222) byte per pixel. Do not equate wire row size
  with bitmap stride. The watch measures request to final chunk, not a single
  radio round trip or a theoretical bandwidth.
- The watch only requests one format at a time, checks header and contiguous
  chunk lengths, and clears a failed image before retry. AppMessage ACK is not
  device-render proof; do not treat successful phone sends as correct display.
  As originally designed, no transfer nonce exists for packets delayed across
  a timeout/retry. If delayed packets prove possible on hardware, add one
  echoed through header and chunk, and test explicitly.
- The nibble check must use the SDK's row-info accessor for a circular
  framebuffer, not assume a linear global stride. See [Pebble framebuffer
  docs](https://developer.repebble.com/guides/graphics-and-animations/framebuffer-graphics/).

## Verification and known unknowns

1. Install the [SDK](https://developer.repebble.com/sdk/) for emery/gabbro and
   run `pebble sdk list` and `pebble build` from a clean checkout. Inspect
   the PBW for both platforms and the JS bundle; retain build logs. Exercise
   graphics in emulator first; emulator transport is not hardware evidence.
2. Record device/firmware, phone OS/app version, approximate range, inbox
   allocation, exact bytes, elapsed time, and free heap before request,
   after allocation and after transfer for both formats.
3. Check straight grid, expected clipping on the round screen, correct color
   bands and a recorded nibble result. Repeat at least five completed
   alternations; record timeouts and alloc failures. Stable heap is an
   observation, not proof of no leak.
4. Probe a phone disconnect, a shake during transfer (must not start another),
   and recovery after timeout. Record raw observations before tuning.
5. Maximum AppMessage inbox, actual image memory and speed remain unverified;
   4096 is a fallback request, not an independently measured safe maximum.

December 2026 review: a clean SDK 4.44 build produced a PBW containing emery and gabbro binaries and a bundled PebbleKit JS entry. A mock phone AppMessage check covered both geometries and depths with three chunk sizes and a simulated retry per run; run it with `node tests/phone-transfer.cjs`. It can also check bundled JS with `node tests/phone-transfer.cjs build/pebble-js-app.js`. Both emulators displayed a completed 4bpp image and correct nibble probe: Emery (`22KB 1.24s`, `free 114K>92K>92K`, `inbox 8200 nib hi ok`) and Gabbro (straight grid and circular yellow rim; `33KB 0.35s`, `free 114K>81K>81K`, `inbox 8200 nib hi ok`). These are observations in one run per emulator, not a performance baseline or physical measurements. No captured hardware results are available. The review branch does not change
release status. Keep measurements here or in a checked-in test record, then
summarize durable outcomes in the project portfolio instead of duplicating
implementation context there.
