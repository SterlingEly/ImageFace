# Image Face — product spec, draft 1 (2026-11-01)

> Archived as written on 2026-11-01. Draft 2 (the TallBoy-layouts + Radium-ring
> direction, see PROJECT_CONTEXT.md "Product direction") was proposed but not yet
> written. Corrections since this draft are listed at the end; the text above them
> is unchanged.

Status: DRAFT for Sterling's review. Nothing here is built except the transfer spike
(which the research below shows is largely superseded — see "Build strategy").

## 1. Landscape (verified 2026-11-01 from store pages and source)

| App | Platforms | Own images | Notes |
|---|---|---|---|
| **Photo Face** (tomrav/pebble-image-faces, MIT, on the Pebble Appstore) | emery, gabbro | Upload + crop/zoom on a hosted settings page; galleries; 23 CC0 samples | 10 clock styles incl. custom fonts, any of 64 colours for ink and bar, 3x3 grid of data points (date, battery, steps, HR, temp, weather, phone status), clock at top/middle/bottom, per-image overrides, shake/timer rotation, on-watch cache. Actively maintained (last push 2026-10-30). |
| **Retro Photo Face** (Brian Ouellette, v1.2) | all incl. gabbro | Image from a URL | Analog hands or LCD digital, tick marks, brightness. Optional PayPal tip. |
| **Face Boss** v3.61 | incl. gabbro | Premium only (3-day trial) | Full layer builder. Freemium. |
| img999 v2.0 | no gabbro listed | Image from a URL | Theme codes. |

Price of Photo Face was **not verified** (store page not read). Check before deciding.

## 2. Honest positioning

Photo Face already covers: own photos, top/middle/bottom time, fonts, 64-colour ink, a few info
lines, both target platforms, free-looking, open source. "A free image face with configurable
time placement, font, colour and info lines" is **not** a gap any more.

What could still be ours (hypotheses — none validated with users):
1. **Designed layouts, not a grid editor.** Named presets with real typographic hierarchy,
   composed for a round screen, instead of 9 cells and chips.
2. **Legibility handled for you.** Pick the ink/outline from the image under the text so a
   photo never makes the time unreadable.
3. **Ambient information** (the Radium/TallBoy idea): steps, battery, weather as a rim arc or
   colour, not just text lines. Nothing in the landscape does this.
4. **Round-first.** Text and glyphs set along the circle; nothing clipped by the bezel.

If after trying Photo Face on a Round 2 none of 1–4 feels like a real improvement, **use Photo Face**.

## 3. Layouts (the mockup, mocks/layouts.png, was never committed; see Corrections at the end)

All layouts: time is the hero; date is small and always directly with the time block.

| # | Name | Time | Date | Info |
|---|---|---|---|---|
| L1 | **Time Bottom** (default; matches the FF VII reference) | large, just below centre | small, under time | optional 1 line above centre |
| L2 | **Time Top** | large, upper third | small, under time | optional 1 line near bottom |
| L3 | **Centred** | large, on the centre line | small, under time | up to 2 lines: one above, one below |
| L4 | **Bottom + Rim** | as L1 | as L1 | steps as a rim arc, battery as a marker on it, 1 text line |

Rules: text always outlined or shadowed for legibility; every block stays inside the circle's
chord at its Y position; 24h/12h follows the watch setting.

## 4. Info lines (max 2 text lines + the rim)

Candidates: date (always), weather + temp, steps, battery, heart rate (emery only),
next sunrise/sunset, UV, AQI (Open-Meteo, already used in Radium 2), phone-disconnected glyph.
Each line = one field, user-chosen, separated by "·". Reuse Radium 2's field registry and
plain-ASCII weather strings ("72F" — no degree symbol).

## 5. Typography and colour

- 4 curated clock styles to start (not 10): system Bold, system Light, one condensed display
  face, one monospace/LCD. Fonts must be licensed for bundling (OFL/Apache).
- Ink: Auto (default — picks black/white + outline from the image region behind the text),
  or any of the 64 palette colours.
- Optional scrim bar behind the text: Auto / off.

## 6. Image pipeline

Constraints learned from Photo Face's source (not from guesswork):
- Round 2 has ~128 KB of app RAM; a 260x260 8-bit bitmap is 67.6 KB beside its PNG, too much.
  They decode strip packs into a 6-bit canvas of just the circle's pixels (~39.8 KB).
- Persistent storage is **1 MiB on PebbleOS 4.9.171+** (4 KB before) in 256-byte records, so
  images CAN live on the watch on current firmware. (An earlier message in this thread said
  colour images couldn't be persisted — that was wrong for current firmware.)
- Dither once, against the panel's real palette (2 bits/channel); serpentine scan, error damping
  0.82, dead-zone 12/255, downscale in linear light.
- A single 32 KB arena allocated at launch avoids heap fragmentation.
- Watchfaces get **no touch and no buttons**; rotation is shake or timer only.

## 7. Build strategy (decision needed)

| Option | What | Pros | Cons |
|---|---|---|---|
| **A. Contribute upstream** | PRs to tomrav/pebble-image-faces: new layout presets, auto-contrast, rim | Zero engine work, ships to existing users | Their maintainer decides; our "slick" vision may not fit |
| **B. Fork (MIT)** | Keep engine + transport + image converter; replace overlay/config with our layouts | Proven engine, fastest route to a distinct product | Own the maintenance; must keep MIT notice; hosting for settings page (Cloudflare Pages) |
| **C. From scratch** | Our spike → full engine | Full control | Re-solves heap fragmentation, persist journaling, retry/ordering bugs already solved upstream. Not recommended. |

Recommended: **try Photo Face on your Round 2 first**; if you want something distinct, **B**.
The transfer spike in this repo is only useful as a diagnostic (e.g. to measure heap on
gabbro); its 8 bpp mode will probably fail on gabbro for the RAM reason above.

## 8. Open questions for Sterling

1. Is Photo Face free, and how does it look on your Round 2 as-is? (10-minute test.)
2. A / B / C?
3. Which of L1–L4 matter? Is the rim (L4) worth it?
4. Info lines: which 3 fields do you actually want?
5. Store identity: new app name (verified only that none called "Image Face" turned up in search).
6. Hosting: a settings page needs a stable URL for every installed version. Cloudflare Pages
   (as Photo Face does) vs the PebbleKit-JS-only path.

## 9. Not verified

- Photo Face store price and ratings; behaviour on a real Round 2.
- The `ac45…` store entry is Retro Photo Face; I did not find a separate "PhotoWatch" listing.
- Source read: READMEs and AGENTS.md only; C headers not audited.

---

## Corrections since draft 1 (added 2026-12-03)

- **PhotoWatch does have its own listing**: "PhotoWatch" by TomHol, v1.0.6 (updated
  2026-07-27), Pebble Time 2 and Round 2: https://apps.repebble.com/b1ebccd7b52d49e0aff30b44 .
  §1 and §9 above missed it. Its settings page source is public (github.com/czmanix/tomhol-configs,
  `photowatch/`); see docs/competitor-survey-2026-11-01.md.
- **Photo Face's listing** is https://apps.repebble.com/c1609136e0a3430bb1bf52b1 ("Case", v1.4.1,
  2026-10-15). Price is still not stated on either page.
- **Recommendation changed** after the survey: fork Photo Face's MIT engine (option B) and build a
  new layout/overlay layer, rather than "try A first". Not decided by the owner.
- **The mockup image** (`mocks/layouts.png`) was never committed: it was drawn over
  third-party game-disc artwork and cannot go in a public repo. It showed four round layouts:
  Time Bottom, Time Top, Centred with a weather line and a steps line, and Bottom + Rim, at 10:26 / SAT 1.
- **8bpp on gabbro**: §6 implies a full 260x260 8-bit bitmap will not fit. That figure (Photo Face's)
  assumes a PNG held beside the bitmap. The spike holds no PNG, and the emulator showed 114 KB free
  before a request, so 8bpp may fit in the spike. Unverified; 8bpp has mock coverage only.
