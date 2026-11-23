## What this fixes

The automatic intro skip fired 3 ms after the player reported playing, which is when the host accepted `Start`, not when the demuxer can seek. The seek was refused with `InvalidState`, the player died, and the reconnect repeated the same seek three times.

Measured on a QE65Q80R: nine drops across three sources, and two sessions ended in `escolha manual nao abriu em 25001 ms: erro de fonte`. The source sheet blamed the sources, listing all eight as refused by the automatic picker, when nothing was wrong with them.

## What it does

Two conditions before the skip may fire. The position must have moved past 0.25 s, which is the same frame evidence the subtitle settle window has used since #251 and the only proof this TV exposes that the demuxer is running. And a refused seek holds the next attempt for two seconds instead of resending on top of the failure.

Two seconds, not more: the intros on this show are 49-54 s and the skip exists to land in the first seconds of that. A longer hold turns the fix into "the intro is never skipped", which was the first version of this patch.

## Scope

Gated to `NV_TPK40`, the Tizen 4/5 package. The measured case is a Tizen 5.0 set and there is no log from a Tizen 6+ one, so the gate stays where the evidence is; other builds compile the rule to a constant and skip exactly as before.

## Evidence

- `tests/pulo_abertura.sh` builds both sides. With the define, five cases fail without the rule; without it, `tests/pulo_6mais.c` proves the rule always answers yes. Building the first binary without the define makes it fail five cases, so the gate bites.
- The timing is asserted, not assumed: worst case to a skippable state is 3.9 s against the 49 s shortest intro.
- The manual skip is untouched: `podePular` has one caller, the auto skip, and the two manual paths call `pularTrecho` directly.
- On the TV: no `InvalidState`, no drops, and the sheet no longer blames good sources.
