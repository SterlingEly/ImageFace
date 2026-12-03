# Image Face

A planned watchface for the **Pebble Time 2** and **Pebble Round 2**: your own photo, a large and
easy-to-read time, a small date and a few optional info lines, in a handful of designed layouts
that leave room for the picture.

**Status: experiment, not released.** There is no store listing yet (submission has not been
planned). The face itself has not been built. This repo currently holds a **transfer spike**,
a diagnostic face used to measure how well an image can be sent from the phone to the watch.

## The idea

Photo faces already exist for these watches (see `docs/competitor-survey-2026-11-01.md`). Image
Face aims to be the simpler, better-composed one: system fonts, a short list of useful info lines,
optional ambient arcs (steps, battery or day/night) and layouts that include stacked left/right
arrangements, borrowed from the sibling faces [TallBoy](https://github.com/SterlingEly/TallBoy) and
[Radium 2](https://github.com/SterlingEly/Radium2). Direction and open decisions are in
[PROJECT_CONTEXT.md](PROJECT_CONTEXT.md).

## What the spike does

It generates a test chart on the phone (blue bands, a white grid, a yellow rim and a red/blue
probe pixel pair; no photos, no network) and streams it to the watch. The watch draws it full
screen with the time and a report:

```
4bpp 33KB 2.31s          format, size, request -> last chunk time
free 61K>27K>27K         free heap: before request > after allocation > after transfer
inbox 8200 nib hi ok     AppMessage inbox size; 4-bit nibble-order check
```

(Example numbers.) Shake your wrist to switch between 4-bit and 8-bit colour and fetch again.

Try it: import `SterlingEly/ImageFace` (branch `main`) into CloudPebble, or run `pebble build` and
`pebble install --emulator gabbro`. Known bugs and their fixes are listed in PROJECT_CONTEXT.md.
Nothing here has been run on a real watch yet.

## Credits

Design: Sterling Ely. Implementation: Sterling Ely & Claude; review and emulator testing by Lumen.
Image-handling ideas from Photo Face (tomrav/pebble-image-faces, MIT) and PhotoWatch (TomHol).

Contributors: read [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md) before changing code.
Store listing: [STORE_LISTING.md](STORE_LISTING.md) (not published).

## License

Copyright © 2026 Sterling Ely.

- **Code** (the C and JavaScript source and the build files) is licensed under the GNU General Public License, version 3 or (at your option) any later version. The full text is in [`LICENSE`](LICENSE).
- **Images and written material** (icons, screenshots and the Markdown documents) are licensed under [Creative Commons Attribution-ShareAlike 4.0 International](https://creativecommons.org/licenses/by-sa/4.0/) (CC BY-SA 4.0).

Both licenses let anyone share and adapt the work, as long as they credit the author and release their version under the same terms.

There is no third-party code in this repository. Photo Face is credited above for ideas only. If its image engine (MIT licensed) is adapted later, its MIT notice must be kept with that code; MIT code can be included in a GPL project.
