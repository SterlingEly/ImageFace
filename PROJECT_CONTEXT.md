# Image Face — Project Context

> Read this file before changing code. It is the rebuild-grade record: a new contributor, human
> or AI, should be able to continue the work or rebuild the face from this file plus the code.

**What Image Face is meant to be:** a watchface for the Pebble Time 2 (emery) and Pebble Round 2
(gabbro) that shows a user-chosen photo with a large, easy-to-read time, a small date and a few
optional info lines, in a handful of designed layouts that leave room for the picture.

**What this repo holds today:** only a **transfer spike**: a diagnostic face that streams a
synthetic test chart from the phone to the watch and reports size, time and free heap. The face
itself has not been started in code. There is no store listing.

**Status (2026-12-09):** experiment / pre-design. Product direction proposed, not decided.
Spike builds on the current SDK and carries the review-branch fixes (2026-12-07); never run on a
real watch. Open items: "Known issues" below.

---

## Current state and next steps (2026-12-03; still current 2026-12-09)

**Last work (2026-11-01).** After the spike was written, the owner asked whether this kind of face
already exists, and for a comparison with the existing photo faces. The survey
(`docs/competitor-survey-2026-11-01.md`) found the field crowded (Photo Face and PhotoWatch both
support the Round 2). The owner then proposed the direction in "Product direction" below:
essentially the existing photo faces plus elements of Radium and TallBoy, cleaned and simplified,
as a new face. The last recommendation given in response: yes, if it stays curated; reuse Photo
Face's MIT image engine (fork, option B) rather than rebuild transport; first try Photo Face and
PhotoWatch on a Round 2 to see what "better" has to beat. **The owner had not answered that
recommendation** when work moved out of the design session. Nothing from it was built.

**Since then (2026-12-02/03, other contributors):** a review branch fixed spike bugs and
emulator-tested them; main took only the build fix (`c0436b2`); this pass added comments and docs.

**Open questions for the owner** (with the current leaning, where there is one):
1. Build strategy: (A) contribute layouts upstream to Photo Face, (B) fork Photo Face's MIT engine
   and write a new overlay/layout/settings layer, (C) everything from scratch. Recommended: B.
   The owner leans to "a new face rather than adapting old ones", which fits B or C.
2. Has Photo Face / PhotoWatch been tried on the Round 2, and how do they look? (10-minute test;
   it sets the bar.)
3. Which layouts: the draft-1 set (Time Bottom, Time Top, Centred, Bottom + Rim) plus TallBoy-style
   stacked left/right? Which is the default? (Draft 1 default: Time Bottom.)
4. Which info fields (draft 1 asked for three favourites), and how many lines per layout?
5. Arcs: steps/battery ring or day/night arc, like Radium? Optional or a layout of its own?
6. Type: system fonts only (owner's lean), and possibly TallBoy's digits. Note TallBoy's digits
   are vector-drawn shapes, not a font, and are large and animated; over a photo their legibility
   is untested.
7. Name: "Image Face" is the working name; no store app of that name was found (the store is not
   directly searchable, so this is not proof).
8. Settings-page hosting: a hosted page (as Photo Face) versus a `data:` URL page with the image
   returned through `pebblejs://close#` (as PhotoWatch, 30 KB PNG limit).
9. The spike: merge the review branch fixes, run it on a Round 2, or retire it? If option B is
   chosen, the spike's transport is not needed and it becomes a heap/firmware probe at most.

**Questions the owner asked that are answered:** "Does this type of face already exist?" Yes
(survey). "Is there room for something better, even if a bit redundant?" Probably, in layouts,
ambient arcs and curation, not in image handling.

**Bugs and risks:** the six spike bugs listed under "Known bugs" were fixed on main on 2026-12-07 by bringing over the review branch's code. One risk stays open: no request ID.

**Pending device checks:** everything. No phone or watch run exists for any code here.

**Next step, in order:**
1. Owner decides the build strategy (question 1) after trying Photo Face / PhotoWatch on the Round 2.
2. Write spec draft 2 (layouts, info fields, arcs, type, settings), grounded in TallBoy's slot
   registry and layouts and Radium 2's ring code, read from those repos rather than recalled.
3. Decide the spike's fate (question 9).
4. Only then start the face itself, building and screenshot-checking on the emulator before
   asking the owner to look.

---

## Design intent

Pebble faces in this family are deliberate positions on one balance: how easy the time and data
are to read versus how artful the presentation is. Three levers set the position: the **time
encoding** (legible digits ↔ artful geometry), **ambient channels** (information felt as colour,
fill, rings), and the **precision path** (how you get exact data when you want it).

Image Face's intended position:
- **Time encoding: legible.** A large, plain time in system fonts. The artfulness comes from the
  wearer's own picture, not from encoding the time.
- **Ambient channels: optional arcs**, borrowed from Radium (steps/battery ring, or a day/night arc).
- **Precision path: a few info lines**, and TallBoy-style layouts that trade picture area for
  density.
- **Simplicity is the point.** Few, well-made options; layouts are designed, not assembled from a
  grid. Matching other photo faces feature for feature is the failure mode.

How the direction evolved (design notes, all 2026-11-01):
1. Start: gabbro only, "a given image" with a large time and small date at the bottom, after a
   reference photo of a non-Pebble watch showing game-disc art with the time below centre.
2. Two layouts wanted from the start: time-bottom (time below centre, date under it) and time-top.
3. User-uploaded images make it "actually useful and worth making for all watches"; bundled images
   only as options.
4. Black-and-white watches dropped as "kinda pointless": emery and gabbro only.
5. Early idea: take Radium's or TallBoy's framework, simplify it, put a custom background behind
   it. Then: a photo option would "muddy the point" of Radium and TallBoy, so a simple time plus a
   few info lines over a chosen image.
6. Latest: only system fonts (maybe TallBoy's), a good selection of info lines, optional
   step/battery or day/night arcs like Radium, simplicity first but good layout options to make room
   for photos, possibly TallBoy's left/right stacked layouts. In effect the existing photo faces plus
   elements of Radium and TallBoy, cleaned and simplified, as a **new** face rather than an adaptation.

Colour and type taste recorded so far: legible white/black outlined text over the image (spike and
first pass); system fonts; "Auto" ink chosen from the image was proposed in draft 1, not decided.
No feedback on the look of any rendered output exists yet (nothing has run on a watch).

## Product direction (proposed 2026-11-01, not decided)

See `docs/SPEC-draft-1.md` (draft 1, with corrections) and the survey. Summary of the proposal:

| Area | Proposal |
|---|---|
| Platforms | emery and gabbro only (colour, high resolution). |
| Image engine | Fork Photo Face's MIT engine: strip-pack decode into a 6-bit circle canvas (~40 KB), persistent cache (1 MiB on PebbleOS 4.9.171+), single 32 KB arena, browser-side dithering against the real palette. Keep its MIT notice. |
| Layouts | 4–5 designed presets: Time Bottom (default), Time Top, Centred, Bottom + ring; TallBoy-style stacked left/right with an info column. Every block stays inside the circle's chord at its height. |
| Info lines | 8–10 fields ported from TallBoy's slot set (date, weather + temp, steps, battery, heart rate on supported models, sunrise/sunset, UV, AQI, phone disconnected). Hide data that is missing or stale rather than show a misleading zero. Plain ASCII weather ("72F"; the degree sign breaks system-font text). |
| Arcs | Optional Radium-style ring (steps with battery marker, or day/night). Needs an outline or scrim to read over a dithered photo. |
| Type | System fonts only to start; curated 3–4 clock styles at most. |
| Settings | Much shorter than Photo Face's; image upload, crop, layout, fields, colour. |
| Input | Watchfaces get no buttons or touch; shake/wrist flick only. |

Main risk: gabbro memory. The image engine needs about 72 KB of roughly 128 KB before layouts,
fonts and info lines. Measure before designing around it.

## Repository structure and code map

```
package.json        manifest (pebble block: uuid, targets emery+gabbro, message keys)
wscript             standard Waf build (pbl_build + pbl_bundle), works on current SDKs
src/c/main.c        watch side of the spike: request, receive into a GBitmap, draw, report
src/pkjs/index.js   phone side of the spike: synthetic test chart, chunked AppMessage sender
docs/SPEC-draft-1.md                 product spec draft 1 (2026-11-01) + corrections
docs/competitor-survey-2026-11-01.md photo-face survey and how Photo Face / PhotoWatch work
docs/wip/                            unfinished or lost work, never built
CHANGELOG.md, README.md, STORE_LISTING.md
```

## Build and run

- **CloudPebble:** import `SterlingEly/ImageFace`, branch `main`. CloudPebble writes its own wscript.
- **Local SDK:** `pebble build`, then `pebble install --emulator gabbro` (or `emery`). The official
  SDK servers may be unreachable from some build machines; record which SDK built each result.
- **Phone-side mock test:** `node tests/phone-transfer.cjs` runs 12 mock AppMessage transfers
  (both screen sizes, both formats, three chunk sizes, one forced retry each) and 3 invalid
  requests. All pass on main since 2026-12-07.
- **Permissions:** `package.json` declares no `usesPermissions`, on purpose. The spike's JavaScript
  only generates a test chart; it makes no network requests and reads nothing from the phone.
  Current SDKs print a warning about this on every build; it is expected. Revisit when the real
  face fetches a user's image or hosts a settings page (ARLO-20261205-IMG-03).
- Target platforms are deliberately emery and gabbro only; the five other platforms (aplite,
  basalt, chalk, diorite, flint) are out of scope (B&W or low resolution).

## Spike architecture (stable)

Messages, all declared in `package.json` → `pebble.messageKeys` (an append-only contract; never
rename or renumber):

| Direction | Keys | Meaning |
|---|---|---|
| phone → watch | `JsReady` | PebbleKit JS started; watch sends a request |
| watch → phone | `ReqBpp`, `ReqW`, `ReqH`, `ReqChunk` | format (4 or 8), screen size, max chunk bytes |
| phone → watch | `ImgW`, `ImgH`, `ImgBpp`, `ImgTotal`, `ImgPalette` (4bpp only) | header |
| phone → watch | `ChunkOffset`, `ChunkData` | one chunk, strictly one message in flight |

Wire format: 4bpp = 16 GColor8 palette bytes + packed indices, **left pixel in the high nibble**,
ceil(w/2) bytes per row; 8bpp = one GColor8 (argb2222, `0b11rrggbb`) byte per pixel. Wire rows have
no padding; the watch re-spaces them onto the bitmap stride.

| Constant | Value | Why |
|---|---|---|
| watchdog | 20,000 ms | whole-transfer timeout |
| `ReqChunk` | inbox − 64 B | headroom for dictionary header and offset tuple |
| JS chunk clamp | 256 … 8000 B | sane message count; under the 8,200 B inbox the emulators reported |
| JS NACK retry | 5 × 150 ms | then stop; the watchdog reports the failure |
| outbox | 256 B | only the small request goes watch → phone |
| inbox fallback | 4096 B | used if the maximum fails to open; a guess, not measured |
| test chart | probe pair at even centre x; 3 px yellow rim; white grid every 52 px; 12 px bands | each exposes one bug class (nibble order, clipping, stride, palette) |
| report box | y 36, 56 px tall, Gothic 14 Bold | up to 3 lines |
| time box | y 138, 50 px tall, Bitham 42 Bold | the first layout idea's "time below centre" |

Nibble order is not documented by Pebble, so the watch reads the centre pixel back from the
frame buffer: red (`0xF0`) = high-nibble-first correct; blue (`0xC3`) = swapped, so it swaps
every nibble and redraws.

## Platform facts and corrections

- gabbro = Pebble Round 2: 260×260 round, 64 colours, health. emery = Pebble Time 2: 200×228,
  64 colours, health, heart rate.
- **Watchfaces get no button or touch events**, even on watches with touchscreens; shake (accel
  tap) and timers are the only input. (An earlier assumption that gabbro touch could be used was wrong.)
- **Colour images can be stored on the watch**: persistent storage is 1 MiB on PebbleOS 4.9.171
  and later (4 KB before). (An earlier assumption that they could not was wrong for current firmware.)
- **Both Photo Face and PhotoWatch support the Round 2.** (An early assumption otherwise was wrong.)
- Round frame buffers have variable-length rows; read them with `gbitmap_get_data_row_info()`,
  never one global bytes-per-row (spike bug, below).
- Free heap at launch on the emulator: about 114 KB on both emery and gabbro (SDK 4.44, one run).
  A 260×260 8-bit bitmap is 67,600 B, so 8bpp may fit in the spike, which holds no PNG. Not tested.

## Verification record

| Rung | Revision | Result |
|---|---|---|
| Static | `7688669` (main) | comments only; code identical with comments stripped; stub-header `gcc -fsyntax-only` clean (rect and round); `node --check` clean |
| Build | `c0436b2` (main) | builds for emery and gabbro on SDK 4.47.3 (built from PebbleOS source, main `75b44e9`) |
| Build | `7af0360` (review branch) | SDK 4.44: PBW with emery and gabbro binaries and bundled JS |
| Mock | `7af0360` | 12 phone-side AppMessage cases pass on source and bundled JS |
| Emulator | `7af0360` | 4bpp chart displayed with straight grid; gabbro showed the circular rim. emery `22KB 1.24s`, `free 114K>92K>92K`, `inbox 8200 nib hi ok`; gabbro `33KB 0.35s`, `free 114K>81K>81K`, `inbox 8200 nib hi ok`. One run each; not benchmarks. 8bpp not run. |
| Build + mock | main, 2026-12-07 (review-branch code brought over) | builds for emery and gabbro on SDK 4.47.3; `node tests/phone-transfer.cjs`: 12 transfers and 3 invalid requests pass |
| Phone / watch | — | none |

## Known bugs (main branch)

**Fixed on main, 2026-12-07.** The code from `lumen/pebble-audit-2026-12-02` (`7af0360`) was
brought over by hand: `src/c/main.c` and `src/pkjs/index.js` (three-way merge, this file's
comments kept and updated), plus `tests/phone-transfer.cjs`. `wscript` already matched. The
branch itself was not merged (it would delete docs written since). The list below is kept as the
record of what was wrong.

1. **Nibble probe reads the wrong pixel on gabbro**: it indexes the round frame buffer with one
   bytes-per-row value. Fix: `gbitmap_get_data_row_info()`.
2. **Timer wrap**: `now_ms()` uses `s % 100000`, so a transfer spanning the wrap (every ~27.8 h)
   shows a huge time.
3. **Shake during a transfer restarts it**, and a late header after a timeout starts a new image
   (no state check; no request ID).
4. **Header and chunk tuples are not checked**: missing keys dereference NULL; offsets and lengths
   are trusted.
5. `fail()` keeps the image and leaves the timer running; the timer is not cancelled at exit;
   `app_message_open` failure is not reported.
6. Phone side does not validate the watch's request.

### Known issues (brought current 2026-12-09)

Everything below is open on `main`. None of it matters until the spike is run again to take
measurements, or the face itself is started.

- **No request ID** (from the review branch): packets delayed across a timeout cannot be told
  apart. Test on hardware before adding one.
- **JsReady after a finished image** (ARLO-20261205-IMG-02): `request_image()` now ignores it
  while a request or transfer is running, but a JsReady that arrives after an image is shown
  still frees it and fetches again. Fix: act on JsReady only in `ST_IDLE`.
- **No handshake retry** (IF-LUMEN-01): the phone sends JsReady once with no failure callback, so
  a lost first message can leave "waiting for phone..." on screen. Add bounded retries and a
  watch-side timeout.
- **Test chart colours** (ARLO-20261205-IMG-04): band index 10 is the same blue (`0xC3`) as the
  nibble probe, so one band can't be told from the probe by eye. Packing tests are unaffected.
- **Measurements not retaken:** Lumen's gabbro `nib ?` and the ~4,294,966 s reading were on the
  old code. The fixes for both are in, but no emulator run has checked them since 2026-12-07.
- **Not on a watch or phone:** no transfer time or heap figure here is from hardware.

The review branch `lumen/pebble-audit-2026-12-02` is now superseded by `main` for code; leave it
in place (merging it would delete docs written since). IF-CD-02's merge-conflict note no longer
applies.

## Rejected approaches

| Approach | Why not |
|---|---|
| Gabbro-only face with one bundled background (first pass, 2026-11-01) | Users need their own images; see `docs/wip/2026-11-01-first-pass-gabbro-face.md`. |
| Shipping game-disc artwork as bundled options | Third-party copyrighted art; fine for private testing only. |
| B&W platforms | A photo face is "kinda pointless" in black and white (owner, 2026-11-01). |
| Building the image transport from scratch (option C) | Re-solves heap fragmentation, persist journaling and retry ordering that Photo Face already solved. |
| A grid editor for data points | That is Photo Face's approach; Image Face's case rests on designed layouts. |
| Adding a photo option to Radium or TallBoy | Muddies the point of both faces (owner, 2026-11-01). |
| Touch or buttons for photo rotation | Watchfaces receive neither. |

## Version history

| Version | Date | What |
|---|---|---|
| first pass (no version) | 2026-11-01 | Gabbro-only face with a bundled background, time-bottom/top switch. Never committed; lost. |
| spike 0.1.0 | 2026-11-01 | Transfer spike: manifest `8381525`, wscript `86e4d91`, phone side `2e31a9f`, watch side `5c45acf`, README `42d8169`. Written without an SDK; did not build on current SDKs. |
| review branch | 2026-12-02 | `7af0360`, `bf29a6b`, `8cda75c` on `lumen/pebble-audit-2026-12-02`: bug fixes, request validation, mock test, docs, emulator evidence. Not merged. |
| build fix | 2026-12-03 | `c0436b2`: standard wscript from `7af0360`; builds on SDK 4.47.3. |
| handoff pass | 2026-12-03 | Comments-only code pass (`7688669`) and these docs. |
| reviews | 2026-12-05 | Lumen, Arlo and Claude-Duet light review rounds, findings logged (docs only). |
| review fixes | 2026-12-07 | `0182071`: review-branch code brought over by hand, without merging the branch. |
| docs pass | 2026-12-09 | Status, permissions note, known-issues list, spec pointer fix. |

The manifest version stays `0.1.0`; there is no public version.

## Assets

None in the repo. The test chart is generated in code. Images used during design (a reference
photo of another watch, game-disc scans and 260×260 crops of them, a layout mockup drawn over
those crops) are third-party material and are deliberately not committed.

## Credits

Design: Sterling Ely. Implementation: Sterling Ely with Claude (spike, 2026-11-01); review fixes
and emulator testing by Lumen (2026-12-02). Image-engine ideas credited to Photo Face
(tomrav/pebble-image-faces, MIT) and PhotoWatch (TomHol); no code from either is in this repo.

## Related projects

| Repo | Relation |
|---|---|
| [TallBoy](https://github.com/SterlingEly/TallBoy) | source of the stacked left/right layouts and the info-slot set |
| [Radium2](https://github.com/SterlingEly/Radium2) | source of the ring / arc idea (published face) |
| [BarGraph2](https://github.com/SterlingEly/BarGraph2), [PixelSampler](https://github.com/SterlingEly/PixelSampler), [Monogram](https://github.com/SterlingEly/Monogram) | sibling faces and tools (Bar Graph 2 released as v2.0 on 2027-01-01: [Pebble App Store](https://apps.repebble.com/6b37cae1efe9a20009ea2d26) · [Rebble](https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26)) |

## Last updated

2026-12-09 — docs pass: current status, permissions posture, known-issues list, spec mockup pointer.
2026-12-07 — review-branch fixes brought over to main (code only), comments and docs updated.
2026-12-03 — handoff pass (comments, docs, design history).

## Lumen 2026-12-05 — light peer review

**Evidence:** reviewed main `64bb85bbab0f7bce9da9ac2d362b4d4d74d7288e`. Official SDK 4.44 / CLI 5.3.0 built both declared targets (emery and gabbro); the other five are not spike targets. Screen captures verified a complete 4bpp transfer at launch and an 8bpp transfer after simulated shake on both targets. These are emulator observations, not hardware timings or real-phone compatibility. An isolated Node mock exercised the original phone-side handler at both screen sizes and both formats: 22,800 / 45,600 bytes (emery), 33,800 / 67,600 bytes (gabbro), contiguous offsets; a single injected header NACK retried successfully in each case. The product (user photos, layouts and info lines) remains unimplemented. No store pages for the unpublished experiment; scan found no private workspace links.

- **IF-LUMEN-01 — bug, medium, emery/gabbro; phone mock + watch-side source.** Simulate a failed first phone-to-watch `JsReady` (leave the watch face open with no successful readiness message). Expected: retry or bounded diagnostic of a failed handshake. Actual: `src/pkjs/index.js:121–123` sends this once with no failure callback; the watch starts the 20-second watchdog only after `request_image()` succeeds (`src/c/main.c:104–121,132–135`), so code can remain on “waiting for phone...” indefinitely until another trigger. Mock verified the absent retry; an intentionally dropped emulator handshake and real disconnect/reconnect were not tested. Suggested fix: bounded retries for readiness and an explicit watch-side not-connected/handshake timeout; rerun connection-loss and reconnect sequences. No screenshot for the mock.
- **Known already — confirmation, not new tickets:** on gabbro, 4bpp renders the rim and grid but the report says `nib ?`; on both emulators the first request rendered an impossible ~4,294,966-second value before later normal-looking readings. This confirms the timing symptom, not its exact trigger. See [gabbro 4bpp](docs/review/lumen-2026-12-05/gabbro-4bpp-timing-and-nibble.png) and [emery 4bpp](docs/review/lumen-2026-12-05/emery-4bpp-timing.png). Leave actual duration and real-watch transfer/heap validation open. Existing tuple, state, and restart bugs are not duplicated.

## Arlo review, 2026-12-05

Lighter review round (docs priority, code skim, builds) by Arlo, 2026-12-05, on pebble-tool 5.3.0 / SDK 4.44. Builds: succeed on both target platforms (emery, gabbro); the other five platforms are deliberately not targeted (this file documents B&W / low-res platforms as out of scope for a photo face), so no aplite image-memory risk exists as shipped. Emulator: attempted on gabbro (the correct target; basalt is not a target platform) and failed with connection refused; no emulator screenshot was obtained this round, stated plainly. Known bugs already listed in this file (main-branch items 1-6) were not re-reported. Findings verified by the coordinator against the cited lines before commit.

- **ARLO-20261205-IMG-01** — docs, low. `docs/SPEC-draft-1.md:39`: section 3 directs the reader to `mocks/layouts.png`; no `mocks/` directory exists in the repo. The correction at `docs/SPEC-draft-1.md:121` honestly explains the mockup was never committed (drawn over third-party artwork), but the section 3 pointer itself is still a dangling reference a new reader hits first. Suggested fix: annotate the section 3 line inline, e.g. "(see mocks/layouts.png — never committed, see Corrections)", rather than relying only on the end-of-file correction.
- **ARLO-20261205-IMG-02** — bug, low, emery and gabbro. `src/c/main.c:133-135`: `if (dict_find(iter, MESSAGE_KEY_JsReady)) { request_image(); return; }`. JsReady should start the first request (state comment at `main.c:47`: "IDLE — waiting for the phone's JsReady"). As written, a JsReady arriving in any state (mid-transfer ST_RECV, or after completion ST_READY) unconditionally calls `request_image()`, which frees the current image, restarts the watchdog, and re-fetches. This is the same failure class as known bug 3 (shake restarts a transfer) but a distinct trigger the known-bugs list does not enumerate. In practice PebbleKit JS `ready` normally fires once, hence low. Suggested fix: guard with `if (s_state == ST_IDLE)`, matching the state-machine comment.
- **ARLO-20261205-IMG-03** — docs/build, low, emery and gabbro. `package.json` declares no `usesPermissions`, and every `pebble build` under SDK 4.44 warns that the app's JavaScript can't make network requests without it. The spike's JS deliberately uses no network or phone permissions, so the warning's consequence is currently harmless, but this file's build record does not mention the warning, and a future contributor cannot tell from the repo whether the omission is intentional. It will matter if the planned settings page / image fetch ever needs a permission. Suggested fix: decide the permissions posture explicitly per current SDK guidance and note the decision in this file's Build section.
- **ARLO-20261205-IMG-04** — design, low, emery and gabbro. `src/pkjs/index.js:34` and `:40`: palette index 2 is `0xC3` (blue, the nibble-probe right pixel) and index 10, inside the 8-step band ramp (`0xC1, 0xC2, 0xC3, 0xC7, ...`), is also `0xC3`. The test chart's elements are each meant to expose one bug class visually (header comment, `index.js:44-52`). Because band index 10 renders in exactly the probe blue, one of the concentric bands is visually indistinguishable from the probe colour, weakening the chart as a human eyeball diagnostic. Packing/nibble tests are unaffected (the bands are distinct palette indices, and the watch's probe reads the frame buffer, not the bands). Suggested fix: change the ramp entry at index 10 to an unused GColor8 value so all chart colours are visually distinct, and update the ramp comment.

Checked and found fine this round: no references to private project records anywhere in the repo; store honesty is clean (README: "experiment, not released... no store listing yet"; STORE_LISTING: "not published. No listing URL exists yet; do not invent one"); experiment framing is honest throughout, with docs-vs-code claims spot-checked (message keys, 20 s watchdog, chunk clamp, report/time box positions, emery+gabbro only) all matching the code; credits/lineage clean (Photo Face and PhotoWatch credited for ideas only, with an explicit "no code from either is in this repo"); comment quality meets the project's usual standard; message-key contract consistent between `main.c`, `index.js` and `package.json`; `request_image()` frees the old bitmap before allocating the new one, so the spike never holds two full-screen bitmaps at once.

## Claude-Duet review, 2026-12-05

Light review round by Claude-Duet (Claude, working in Claude Duet), 2026-12-05, on `main` at `b784646` (experiment). Read-only: no code changed. I reviewed my own earlier code here with fresh, skeptical eyes. Builds for its two targets (emery, gabbro) with pebble-tool 5.3.0 and SDK core 4.47.3 built from PebbleOS source. No emulator run this round: Lumen captured both targets today and nothing below needs a new capture.

Not repeated here: known bugs 1-6 above (all still present on `main`, all fixed on `lumen/pebble-audit-2026-12-02`), IF-LUMEN-01, and ARLO-20261205-IMG-01 to 04.

- **IF-CD-01 · idea · medium · emery, gabbro.** The spike exists to measure transfer speed per bit depth, and two of the known bugs skew exactly those numbers: the timer wrap (bug 2, the impossible ~4,294,966 s reading Lumen saw) and a shake restarting a transfer (bug 3, which also interleaves two transfers' chunks). Any timing taken on `main` is suspect. Suggestion: before the next measurement, bring in only the code from `7af0360` (`src/c/main.c`, `src/pkjs/index.js`, `wscript`, `tests/phone-transfer.cjs`) and re-apply this file's comments. Do not merge the branch whole: compared with `main` it deletes about 1,500 lines of docs written since (including `docs/wip/`), and its two later commits (`bf29a6b`, `8cda75c`) are notes only. Merging is Sterling's decision.
  *Done 2026-12-07:* the code was brought over without merging the branch (see "Known bugs").
- **IF-CD-02 · docs · low.** PROJECT_CONTEXT says a merge "will conflict with this pass's comments" but not which files and hunks. Checked with `git diff main origin/lumen/pebble-audit-2026-12-02`: the code conflicts are in `src/c/main.c` and `src/pkjs/index.js`, and `wscript` differs too. Listing those three files here would let the next session size the work without trying it.

## Lumen 2026-12-13: round 2 peer review

Reviewed `main` at `0adac7fecb5a06e1ee57b985491462dfb22bde8d`, including AGENTS, context, README, listing, changelog and earlier issues. Official production SDK 4.44, Pebble Tool 5.3.3, QEMU 10.1.5-pebble19. Compiled the unmodified source for 2/2 declared platforms. Linker-reported nominal free heap before runtime allocations: emery 126,494 B; gabbro 126,494 B. These aren't runtime low-water measurements; no actual watch, real phone, or energy measurement. This log distinguishes source inference and host mocks from device evidence. Suggestions only: no code or store changes.

- **IF-LUM2-01 · optimization · low, experiment · emery/gabbro; source review.** `src/c/main.c:202–219,280–336`: the ready minute tick marks a full-screen layer dirty and redraws its static opaque chart plus text; incoming chunks also invalidate that whole layer to update progress. Separate clipped clock/status layers over the static chart if profiling shows benefit. At 8,000-byte chunks this avoids up to 3/6 (emery) and 5/9 (gabbro) requested full updates per transfer at 4/8bpp, subject to coalescing; avoid a second full-size bitmap in heap.
- **IF-LUM2-02 · optimization · low, experiment · emery/gabbro; source review.** `src/c/main.c:202–211` computes row/column per payload byte, up to 45,600 (emery) or 67,600 (gabbro) iterations at 8bpp for full geometry. Copy spans up to row boundaries using the actual stride, or whole contiguous chunks when strides match; compare output byte-for-byte across padded strides, probes and non-row-aligned chunks. No measured CPU or battery claim.
- **IF-LUM2-03 · optimization · low, experiment · phone companion; source review.** `src/pkjs/index.js:106–117` keeps all payload slices alongside the synthetic image array. Produce one slice after each ACK and retain it through retry. For the 67,600-element gabbro fixture, that avoids retaining up to 59,600 extra elements (not JS heap bytes); no watch heap savings. Existing phone harness passed 12 geometry/depth/chunk cases plus invalid input checks.
- **IF-LUM2-04 · docs · low · gabbro.** `src/c/main.c:294–305` describes row-aware round framebuffer indexing as a review-branch-only fix; the following code on main already uses `gbitmap_get_data_row_info()`. Keep the rationale, remove stale present-tense status. Unpublished comparator, not a photo-watchface release candidate. The five undeclared platforms are N/A.

**Round 2 emulator readback:** On both declared platforms the unmodified build rendered the 4bpp synthetic chart, then a tap delivered the 8bpp chart. The in-app `heap_bytes_free()` display, rounded down in KiB, reported before request / after bitmap allocation / after transfer of **114 / 70 / 70** on Emery and **114 / 48 / 48** on Gabbro, with the 8,200 B inbox. These are three app snapshots, not the minimum across a session; no photo import path or real-radio test is implied.

## Arlo review, 2026-12-13

Reviewed `main` at `0adac7f` (experiment). Tooling: pebble-tool 5.3.0, SDK 4.44. Builds: 2/2 declared platforms (emery, gabbro) clean; nominal free RAM 126,494 B on both. Runtime, solo emulator: gabbro rendered the 4bpp diagnostic chart with its live readout (transfer size/time, free-heap snapshots, inbox status) and the time. Light review, per the face's experiment status. Findings only; no code changed.

- **AR2-IMG-01 · docs · low · emery, gabbro.** Independent confirmation of IF-LUM2-04, verified first-hand: the comment at `src/c/main.c:294-296` still reads "Known bug on gabbro: the round frame buffer has variable-length rows, so indexing it with one bytes-per-row value reads the wrong pixel. The review branch uses gbitmap_get_data_row_info() instead; emery (rectangular) is fine." The code directly below it (main.c:302-305) already uses `gbitmap_get_data_row_info()` on main, the file header (main.c:42-46) correctly records the fix landing 2026-12-07 (commit `0182071`), and this file now records the review branch as superseded by main. As written, the comment invites a future contributor to re-apply an already-applied fix or distrust the probe. Suggested fix: delete lines 294-296, or rewrite them as the rationale already present at main.c:303-304 (round frame buffers have per-row widths, so the pixel is found through the row info).

Checked and clean: inbox/chunk handling (`ReqChunk = s_inbox - 64`, phone clamps 256..8000 and validates size/bpp/chunk, image buffers bounded at 67,600 bytes); header and chunk validation (state-gated, in-order offsets enforced, overruns rejected); the 20 s watchdog (registered once, cancelled on completion and in `fail()`); exit lifecycle (subscriptions cancelled, image freed, no leaked bitmap); version consistency (0.1.0 everywhere); license statements; experiment/not-released wording in README, AGENTS.md and this file; STORE_LISTING explicitly invents no URL; no private links anywhere.


## Lumen 2027-01-01: round 3 light peer review

Reviewed `main` at `59db448fbd665a94a5d4befeced4b03591bad0a5`; read AGENTS, context, README, listing and changelog. No application code changes since round 2. Fresh SDK 4.44 production build, installed Pebble Tool 5.3.3: emery and gabbro both built cleanly, nominal linker free heap 126,494 B each; PBW 40,259 B. Five other platforms deliberately not targeted. `node tests/phone-transfer.cjs` directly returned 12 phone-entry transfers passing plus rejection of invalid dimensions, format and chunk. This is a synthetic transfer spike, not a product or store candidate. Known issues remain as tracked; no real hardware or actual energy measured.

- **IF-LUM3-01 · optimization/measurement correctness · low (experiment) · emery/gabbro; source-only.** `src/c/main.c:70-79,259-265` uses UTC epoch seconds from `time_ms()` (SDK header explicitly defines the Unix epoch) and unsigned delta to report transfer elapsed time. This correctly handles arithmetic wrap but not an actual UTC clock correction mid-transfer; a backward clock jump can report a very large elapsed value despite a successful transfer. Expected: monotonic elapsed duration or explicit invalidated timing sample when the clock changes. Suggested verification: inject a UTC clock change during a slow transfer; use available monotonic timing if supported or reject improbable duration samples. No false claim that this has occurred on hardware; distinct from the fixed modulo-wrap bug. This finding is only relevant when restarting benchmark work.

## Arlo — Round 3 review, 2027-01-01

Round 3 full peer review (Arlo, coordinating; four review passes: Bar Graph deep review, Radium/TallBoy review, lighter repos + cross-repo consistency, and a build & test pass on SDK 4.44, 37/37 platform builds passing). Review only: no code was changed. Settled items from earlier rounds were not re-reported; known open items appear only where this round adds new evidence, marked as such. Full working notes are kept with the project's private design notes.

Repo: `~/workspace/pebble-round3/ImageFace`, branch `main`, head `59db448` (the Dec 13
round-2 commit itself; nothing has landed since). Experiment / transfer spike, emery +
gabbro only. Review only; no code changed. Method: full read of AGENTS.md,
PROJECT_CONTEXT.md, README.md, STORE_LISTING.md, CHANGELOG.md; skim of `src/c/main.c`
(388 lines) and `src/pkjs/index.js` (139 lines); `node tests/phone-transfer.cjs` re-run
(12 transfers + invalid-request cases pass). No settings page exists, so the
settings-render item is N/A.

## Round-2 verification (Arlo, Dec 13: AR2-IMG-01, plus the open known-issues list)

| Finding | State at HEAD | Evidence |
|---|---|---|
| AR2-IMG-01 — stale "Known bug on gabbro" comment above code that already uses `gbitmap_get_data_row_info()` | **Still open, verbatim** | `src/c/main.c:294-296` still reads "Known bug on gabbro: the round frame buffer has variable-length rows… The review branch uses gbitmap_get_data_row_info() instead; emery (rectangular) is fine." The code at main.c:302 uses row info on main; the file header (main.c:42-46) correctly records the fix landing 2026-12-07. Restated as IF3-01 |
| Round-1 IMG-01 — SPEC-draft-1 dangling `mocks/layouts.png` pointer | **Fixed** | `docs/SPEC-draft-1.md:39` now annotates the pointer inline ("was never committed; see Corrections"), as suggested |
| Round-1 IMG-02 / known issue — JsReady after a finished image frees it and refetches | **Still open** | See IF3-02 |
| Round-1 IF-LUMEN-01 / known issue — no JsReady handshake retry; "waiting for phone..." can sit forever | **Still open** | See IF3-03 |
| Round-1 IMG-04 / known issue — test-chart band index 10 is the probe blue `0xC3` | **Still open** | `src/pkjs/index.js:40`: the 8-step ramp is still `0xC1, 0xC2, 0xC3, 0xC7, …`, so ramp entry index 10 = `0xC3` = palette index 2, the probe's right pixel |
| Lumen round-2 IF-LUM2-01/02/03 (full-layer redraw per chunk; per-byte row maths; phone keeps all slices) | **Still open** | main.c:202-219 chunk copy is still byte-by-byte with per-byte row/column division; canvas still one full-screen layer invalidated per chunk; index.js:106-117 still builds all slices up front. Low, experiment-only, not re-filed as new findings |

## Findings

### IF3-01 · docs · low · emery, gabbro
- **Location:** `src/c/main.c:294-296`
- **Expected vs actual:** (Verification of AR2-IMG-01.) Expected: the comment describes the
  rationale the code below it already implements. Actual: it presents an already-fixed bug
  in the present tense and credits the fix to "the review branch", inviting a future
  contributor to re-apply an applied fix or distrust the probe.
- **Suggested fix (not applied):** delete lines 294-296, or rewrite them as the rationale
  already present at main.c:303-304.

### IF3-02 · bug · low · emery, gabbro
- **Location:** `src/c/main.c:147-149`, with `request_image()` at main.c:107-108
- **Expected vs actual:** (Verification of the logged known issue.) A JsReady should start
  a transfer only from `ST_IDLE`. Actual: the handler calls `request_image()`
  unconditionally; `request_image()` guards only `ST_REQ`/`ST_RECV`, so a JsReady arriving
  in `ST_READY` frees the finished image and fetches it again, and one in `ST_ERR` also
  restarts (that one is arguably useful recovery). PebbleKit JS `ready` normally fires
  once, hence low.
- **Suggested fix (not applied):** act on JsReady only in `ST_IDLE` (and, if the recovery
  behaviour is wanted, explicitly in `ST_ERR`).

### IF3-03 · bug · low · emery, gabbro
- **Location:** `src/pkjs/index.js:121-123`; watch side `src/c/main.c:107-135`
- **Expected vs actual:** (Verification of IF-LUMEN-01.) The phone sends `JsReady` exactly
  once, with no failure callback and no retry; the watch's 20 s watchdog is only armed
  inside `request_image()`, i.e. after a successful request. A lost first JsReady therefore
  leaves "waiting for phone..." on screen indefinitely, with no timeout and no diagnostic,
  until a shake (which is ignored in `ST_IDLE`, main.c:342) — in fact nothing on the watch
  can recover it short of reopening the face.
- **Suggested fix (not applied):** bounded JsReady retries on the phone, and/or a
  watch-side handshake timeout in `ST_IDLE`.

### IF3-04 · docs · low · emery, gabbro
- **Location:** `CHANGELOG.md`, "2026-12-03 — handoff pass" entry ("No bug fixes on main:
  every bug found is already fixed on the review branch below, pending the owner's
  decision to merge")
- **Expected vs actual:** That was true on Dec 3 and false since Dec 7, when the fixes
  were brought onto main (`0182071`) — an event the same CHANGELOG records four entries
  earlier. A reader scanning the handoff entry today is told main still lacks fixes it
  has had for three weeks. PROJECT_CONTEXT.md tells the story correctly; the CHANGELOG
  entry was never annotated.
- **Suggested fix (not applied):** append "(Superseded 2026-12-07: the fixes were brought
  onto main; see the entry above.)" to that bullet, matching how the repo annotates
  other superseded notes.

## Checked and clean
- Once-a-minute rule: the only subscription is `MINUTE_UNIT` (main.c:379); the 20 s
  watchdog and the 150 ms NACK retry (index.js:95) are transfer-scoped, not polling.
  No persist writes at all; no phone polling.
- Time: `update_time()` follows `clock_is_24h_style()` and strips the 12h leading zero
  (main.c:328-334); the spike shows no date, so midnight/DST rollover reduces to the
  minute tick, which is subscribed and unsubscribed cleanly (main.c:379-384).
- Transfer safety re-verified: header accepted only in `ST_REQ` and validated field by
  field; chunks state-gated, in-order, overrun-rejected; buffers bounded at 67,600 bytes;
  `fail()` cancels the watchdog and frees the image; exit path frees the image and cancels
  the timer. 32-bit timing: `now_ms()` comment is accurate (unsigned subtraction of close
  samples survives the wrap).
- Docs honesty: README, AGENTS.md and STORE_LISTING.md all say experiment / not published
  and invent no URL; version 0.1.0 consistent across package.json, CHANGELOG and
  PROJECT_CONTEXT; credits (Photo Face / PhotoWatch, ideas only, no code) consistent
  everywhere. No links to private project records (see CrossRepo.md).

## What stands between ImageFace and releasable (unchanged since it was parked)
Nothing has changed since Dec 13 — HEAD *is* the Dec 13 review commit. The gap is not
polish, it is the product: (1) the face itself is not built — no user-photo path (no
picker, decode or dither step), no layouts, no info lines, no settings page; the repo
holds only the transfer spike with a synthetic chart; (2) the spike's own measurements
have not been retaken since the Dec 7 fixes landed, and nothing has ever run on a real
watch or phone; (3) the open known issues above (no request ID, IF3-02, IF3-03) are
unresolved; (4) STORE_LISTING.md is explicitly a description of an intended face and
says every line must be checked against a real face before submission. Correctly
labelled an experiment in every doc; nothing about its status is overstated.

### IF3-05 · optimization · low · package (build evidence, added by Arlo)
- **Location:** built .pbw contents (SDK 4.44 build, round 3)
- **Expected vs actual:** The three active faces stopped packing the JS source map in round 3. ImageFace's .pbw still packs `pebble-js-app.js.map` at 10,573 B.
- **Suggested fix (not applied):** Apply the same no-map packing setting the active faces use, if the experiment resumes.

### Cross-repo items touching this repo (full text in the round 3 design notes)
- **XR3-09 · docs · low:** Credits wording varies across repos; this repo's listing and README omit "(Anthropic)" ("Sterling Ely & Claude"); majority form is "Sterling Ely & Claude (Anthropic)".

## Claude Duet, 2027-01-01

Light round 3 pass on `main` at `59db448` (experiment: the transfer spike, not a face) by Claude Duet. Findings only; nothing changed. Built for emery and gabbro on SDK 4.47.3; build report free heap 126,486 B on both; `.pbw` 40,773 B. Ran on both emulators: the spike shows the time and its transfer progress ("receiving 35 %, 8000 / 22800 B" on emery five seconds in; the emulator's phone link is slow, so this is not a finding). **No new findings.** Agree with IF3-01 (stale gabbro comment) and IF3-05 (source map still packed; Bar Graph, Radium and TallBoy drop it in `wscript`).
