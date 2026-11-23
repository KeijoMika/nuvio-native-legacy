# ass-minimal PR descriptions

Base: `namer/subtitle-rewrite` (`e64fa709e`). Seven independent branches, each of which applies cleanly on its own and together in any order:

| File | Branch |
|---|---|
| `fix-ass-worker-nice0-1core.md` | `fix/ass-worker-nice0-1core` (`950392021`) |
| `fix-ass-busy-scale-and-invalidation.md` | `fix/ass-busy-scale-and-invalidation` (`780e4a38a`) |
| `fix-ass-flatten-texture-ring.md` | `fix/ass-flatten-texture-ring` (`6596e9251`) |
| `fix-ass-rigid-layer-cache.md` | `fix/ass-rigid-layer-cache` (`d95ecd47f`) |
| `fix-tpk-subtitle-survives-cdn-404.md` | `fix/tpk-subtitle-survives-cdn-404` (`95f09694a`) |
| `fix-tpk-subtitle-first-cue.md` | `fix/tpk-subtitle-first-cue` (`0acc139be`) |
| `fix-tpk-intro-skip-refused-seek.md` | `fix/tpk-intro-skip-refused-seek` (`58f5e6b2c`) |

`ass-minimal` is the seven applied in that order, with no NuvioM flavor and this directory last. One commit per branch, so a squash before opening a PR is not needed.

Two lanes, worth keeping apart when reviewing:

- The four ASS branches change `src/assrender.c`, `src/assperf.c` and `src/gfx.c`: how a subtitle is **rasterised** once the document exists. That only applies to `S_TEXT/ASS` and `S_TEXT/SSA`.
- The three TPK branches change `src/mkvass.c`, `src/faixas.c` and `src/player.c`: how the document is **obtained** from the file, and when playback may act on it. That is format-agnostic and applies to plain text too.

Reviewing them together is fine because they do not overlap: no ASS branch touches a file a TPK branch touches, and no TPK branch touches another's files.

Two of the TPK branches are gated to `NV_TPK40`, the Tizen 4/5 package: `fix-tpk-subtitle-first-cue` (the scan ordering) and `fix-tpk-intro-skip-refused-seek` (the skip gate). Both defects were measured on a Tizen 5.0 set and there is no log from a Tizen 6+ one, so newer builds keep their previous behaviour rather than inheriting a wait or an ordering measured on an older pipeline. The binary search inside `fix-tpk-subtitle-first-cue` is not gated, because it returns the same answer for less work on every target. `fix-tpk-subtitle-survives-cdn-404` is not gated at all: it is file-reading logic with nothing platform-specific in it.

Open them with, for example:

    gh pr create --repo KeijoMika/nuvio-native-legacy \
      --base namer/subtitle-rewrite --head KeijoMika:fix/ass-rigid-layer-cache \
      --title "$(git log -1 --format=%s fix/ass-rigid-layer-cache)" \
      --body-file docs/pr/ass-minimal/fix-ass-rigid-layer-cache.md
