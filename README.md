# Image Face: phone-to-watch image transfer experiment

**Experimental, unreleased.** Image Face asks whether a full-screen image can
be sent from a phone to a Pebble Time 2 or Pebble Round 2, and how long it takes
and how much watch memory remains. It generates a synthetic test image locally
on the phone, not from your photos, and makes no external network request.

The image shows blue bands, a white grid and yellow boundary for inspecting
packing and clipping. The face overlays time, transfer size and duration, free
heap at three points, and a palette-nibble check. Illustrative output only:

```
4bpp 33KB 2.31s
free 61K>27K>27K
inbox 8200 nib hi ok
```

Once a transfer finishes, shake to switch between the 4-bit and 8-bit formats.
During a transfer, shake is ignored. An allocation failure, timeout, or a
scrambled test chart is a test result, not something to assume never occurs.

There is no store release, install listing, or measured device result captured
here. For the build layout, protocol, rationale and device test procedure, see
[PROJECT_CONTEXT.md](PROJECT_CONTEXT.md).
