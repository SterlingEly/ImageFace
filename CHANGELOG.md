# Changelog

Internal history of the Image Face repo. There is no public release; the manifest version is
`0.1.0` (the transfer spike).

## Unreleased

### 2026-12-12 — AGENTS.md for coding agents
- New `AGENTS.md`: a short entry point for AI coding agents, following the open AGENTS.md convention. It points to `PROJECT_CONTEXT.md`, the build and test commands and the store listings, and states the working rules. No code change.

### 2026-12-09 — docs pass
- PROJECT_CONTEXT: status brought current, a "Known issues" list of what is still open on `main`,
  the permissions posture written down (no `usesPermissions`, on purpose, for now), and version
  history rows for the 2026-12-05 reviews and the 2026-12-07 fixes.
- SPEC draft 1: the section 3 pointer to the never-committed mockup now says so in place.

### 2026-12-07 — review-branch fixes on main
- `0182071`: the code from `lumen/pebble-audit-2026-12-02` brought over by hand (`src/c/main.c`,
  `src/pkjs/index.js`, `tests/phone-transfer.cjs`), comments kept. Fixes the six spike bugs listed
  in PROJECT_CONTEXT. The branch itself was not merged.

### License (2026-12-03)
- Added `LICENSE`: the code is GPL-3.0-or-later. Images and written material are CC BY-SA 4.0. Details in the README's "License" section.

### 2026-12-03 — handoff pass
- Comments only (`7688669`): header comments in `src/c/main.c` and `src/pkjs/index.js` (purpose,
  message flow, wire format, report lines); a why-comment on every function and on the
  non-obvious numbers; known bugs noted where they occur. No code changed (verified with comments
  stripped). Not built with the Pebble SDK.
- No cleanup was needed: no dead code, commented-out experiments or stray debug output.
- No bug fixes on main: every bug found is already fixed on the review branch below, pending the
  owner's decision to merge.
- Docs: new `PROJECT_CONTEXT.md`, `STORE_LISTING.md`, this file, `docs/SPEC-draft-1.md`,
  `docs/competitor-survey-2026-11-01.md`, `docs/wip/2026-11-01-first-pass-gabbro-face.md`;
  README rewritten.

### 2026-12-03 — build fix
- `c0436b2`: standard `pbl_build`/`pbl_bundle` wscript (from the review branch); builds for emery
  and gabbro on SDK 4.47.3.

### 2026-12-02 — review branch (not merged)
- `lumen/pebble-audit-2026-12-02` (`7af0360`, `bf29a6b`, `8cda75c`): round frame-buffer read via
  row info, timer without wrap, shakes ignored during a transfer, header/chunk validation, request
  validation on the phone, cleanup on failure and exit, mock AppMessage test, emulator evidence.

## 0.1.0 — 2026-11-01 — transfer spike
- Manifest for emery + gabbro, phone-side synthetic chart sender, watch-side receiver with heap,
  timing and nibble-order report, README. Written without an SDK; first built 2026-12-02/03.
- Before it: a gabbro-only first pass with a bundled background, never committed
  (`docs/wip/2026-11-01-first-pass-gabbro-face.md`).
