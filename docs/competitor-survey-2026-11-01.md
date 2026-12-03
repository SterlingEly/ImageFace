# Photo watchface survey for emery and gabbro (2026-11-01)

Why this exists: before building Image Face, check whether a "photo background + time + a few
info lines" face for the Pebble Time 2 (emery) and Pebble Round 2 (gabbro) already exists, and
what a new one would have to beat. Store pages and public source were read on 2026-11-01. None
of these faces has been run on a watch for this survey.

## Faces found

| Face | Platforms | Layouts | Info | Images | Source |
|---|---|---|---|---|---|
| **Photo Face** ("Case", v1.4.1, updated 2026-10-15) — https://apps.repebble.com/c1609136e0a3430bb1bf52b1 | Time 2, Round 2 | Clock top / middle / bottom; data points anywhere on a 3x3 grid; per-photo overrides | Date, battery, steps, heart rate, temperature + weather icon (Open-Meteo), phone status | Upload with crop and zoom on a hosted settings page; 23 sample photos; stored on the watch; wrist flick or timer to change photo | MIT: github.com/tomrav/pebble-image-faces |
| **PhotoWatch** (TomHol, v1.0.6, updated 2026-07-27) — https://apps.repebble.com/b1ebccd7b52d49e0aff30b44 | Time 2, Round 2 | Time bar top or bottom; seconds or date | Almost none | Upload or URL; brightness, contrast, saturation, gamma, sharpness, Auto-Fix; live preview; 5 presets | Settings page only: github.com/czmanix/tomhol-configs (`photowatch/`); watch code is a CloudPebble remix |
| **Retro Photo Face** (Brian Ouellette, v1.2, 2026-05-02) — https://apps.repebble.com/ac45c25449a849328976c867 | all, incl. gabbro | Analog hands or LCD digital, ticks | Minimal | Image from a URL | not checked |
| **Face Boss** (v3.61, 2026-10-14) — https://apps.repebble.com/face-boss_692e04717ab5ab0009af05fe | incl. gabbro | Full layer builder | Extensive | Own photos are Premium (freemium, 3-day trial) | closed |
| **img999** (dezign999, v2.0) — https://apps.repebble.com/7e1631e7a96f478f8a9810fc | no gabbro listed | Theme codes | Minimal | Image from a URL | not checked |

Prices for Photo Face and PhotoWatch are not stated on their pages. The numbers shown near the
developer name (Photo Face 73, PhotoWatch 110) are unlabeled, probably hearts.

Other open-source gabbro faces seen while searching (not photo faces; ideas only):
marmarjohnson/moderne (Art Deco, sun-arc weather sweep, moon phase), fsargent/pebble-slow-24h
(24-hour single hand), meded90/pebble-time-2-pixel-faces (starry-digits gabbro PR),
camr0/SimpleRoundWatchFace, OkGoDoIt/pebble-monthgrid, delda/pebble-picto.

## How the two serious ones work

### Photo Face (tomrav/pebble-image-faces, MIT) — READMEs, AGENTS.md and FONTS.md read; C headers not audited

- Round 2 apps get about 128 KB of RAM. A 260x260 8-bit bitmap (67.6 KB) does not fit beside
  the PNG it was decoded from, so images ship as "strip packs" decoded strip by strip into a
  6-bit canvas holding only the circle's pixels (about 39.8 KB).
- Persistent storage is 1 MiB on PebbleOS 4.9.171 and later (4 KB before), so images can be
  cached on the watch. They gate `persist_get_max_size()` on `watch_info_get_firmware_version()`,
  write 256-byte records with an allocation journal, write the header last and hash with FNV-1a.
- One 32 KB image arena is allocated at launch to avoid heap fragmentation.
- Message keys are treated as an append-only wire ABI (run `pebble clean` after changing them).
- Dithering happens once, against the panel's real palette (2 bits per channel): serpentine
  scan, error damping 0.82, dead zone 12/255, downscaling in linear light. The browser
  quantizer (`docs/shared/pebble-image.js`) has a Python twin for bundled images.
- Settings pages are hosted on Cloudflare Pages; the URL is compiled into the app.
- Ten clock styles with OFL/Apache fonts. Images can be bundled, hosted or uploaded.
- Their AGENTS.md asks contributors not to add AI attribution trailers to commits. Respect
  that if contributing upstream.

### PhotoWatch (settings page source read)

- The settings page dithers in the browser and encodes a PNG with UPNG.js (pako). On round
  watches it multiplies a circular mask over the image first, to shrink the PNG.
- It refuses PNGs over 30 KB ("Try to tune the image more").
- The PNG goes to the phone as base64 inside the `pebblejs://close#` return URL. So a ~40 KB
  URL payload from the settings page works in their setup, with no chunked transfer from a
  hosted server. (This answered an open question for Image Face.)
- The time "bar" layouts are fixed overlay PNGs (top/bottom, with date or seconds).
- Image URLs come from a separate uploader page that posts to a free image host.

## Takeaways for Image Face

1. The image engine is solved; don't rebuild it. Photo Face's is the strongest and MIT licensed.
2. What nobody offers: designed layouts, including stacked left/right layouts that leave part
   of the photo clear, Radium-style ambient arcs, and a short curated info-line set with system
   fonts only. That is the room for a new face, if it stays curated. Matching Photo Face feature
   for feature would lose.
3. Legibility over arbitrary photos is the hard design problem (outline, scrim or auto ink).
4. Memory on gabbro is the constraint: about 40 KB canvas plus a 32 KB arena out of about
   128 KB, before layouts and info lines.
