# WIP: first-pass gabbro face with a bundled background image (2026-11-01)

**Status: lost, never committed, never built.** This records what is known so nobody mistakes
it for working code, and so it can be redone quickly if wanted.

## What it was

The first attempt at the face itself, made on 2026-11-01 before the repo existed and before the
transfer spike. Gabbro (Pebble Round 2) only. A bundled 260x260 background PNG, drawn full
screen, with a large time and a small date over it. Two layouts behind a compile-time switch:

| Constant | Value | Meaning |
|---|---|---|
| `LAYOUT_TIME_BOTTOM` | switch | time below centre (default) or time near the top |
| `TIME_Y_BOTTOM` | 138 | top of the time box in the time-bottom layout, px |
| `TIME_Y_TOP` | 46 | top of the time box in the time-top layout, px |
| `DATE_GAP` | -2 | px between the time box and the date box (exact use not recorded; a small negative gap pulls the date up under the time) |

Text was outlined for legibility over the image (the spike's `draw_outlined` is the same idea),
drawn with `GCompOpSet`. The image was `RESOURCE_ID_IMAGE_BACKGROUND`.

Its manifest was an old-style `appinfo.json` (shortName/longName "Image Face", versionLabel
1.0, targetPlatforms `["gabbro"]`, its own UUID `7c3f1b52-9a4e-4d1c-8e26-5b0d3a91f7e4`). The
repo instead uses `package.json` (UUID `0b6f8c1e-5d7a-4e0b-9c53-2a1f6d8e4b97`); don't reuse the
first UUID by accident.

## Why it stopped

The owner wanted user-uploaded images ("then this would actually be useful"), which needs a
phone-to-watch transfer, so work moved to the transfer spike. The background art used for
testing was third-party game-disc artwork, which cannot ship in a public face.

## Based on

Nothing in this repo; it predates the first commit. The `main.c` source was not preserved
(the working copy was lost with its workspace), so no code block follows. The spike's
`canvas_update` plus `draw_outlined` and the constants above are enough to rebuild it.
