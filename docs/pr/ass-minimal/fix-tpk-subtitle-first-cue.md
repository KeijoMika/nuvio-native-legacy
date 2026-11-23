## What this fixes

Subtitles stayed blank for the first seconds of an episode with the language shown as selected, then appeared a minute later.

The reader that pulls the subtitle track out of the MKV walks a chunk list in order, and the window started at the playhead. So the chunk holding the line being spoken was the **last** one reached, not the first. Measured on a QE65Q80R: adopted with 3 of 3260 chunks and 0 bytes of body, first speech 18.7 s later at playhead 67.8 s. The same title resumed at 49 s drew the first cue immediately, because 52 chunks were already collected.

A second report showed the floor of the same defect: 63 chunks of 3129 (2%) read in the first minute, at 36 MB/min, with the playhead already at 101 s. No cue at all for about a minute.

## What it does

The scan reads the chunk containing the playhead first, and delivers it the moment it is read instead of waiting for the periodic window clock. It reopens when the playhead moves more than 5 s in either direction, so an intro skip or a backward seek does not repeat the wait.

The chunk list is sorted by time, so finding that chunk is a binary search rather than a walk. Measured on 3129 points: 103 points examined before, 12 after. Finding it by walking was the difference between a cue in the first read and a cue after a minute, because each step in the real file is a network Range.

## Scope

Gated to `NV_TPK40`, the Tizen 4/5 package, for the same reason as `fix-tpk-intro-skip-refused-seek`: both defects were measured on a Tizen 5.0 set whose demuxer starts the scan far from the playhead, and there is no log from a Tizen 6+ one. Newer builds scan exactly as they did before. The binary search is not gated, because it returns the same answer for less work on every target.

The two TPK subtitle fixes come from the same evening and the same cause: the collector's position relative to the playhead. `fix-tpk-subtitle-survives-cdn-404` is the branch to read first if the question is how the subtitle is obtained at all; this one is what happens when the obtaining works but arrives late.

## Evidence

- `tests/mkvass_boca_ordem.sh`: on one state, without the change the first target is index 1 (10 s), with it index 4 (40 s). The long-list case counts the points examined and fails at 103, which is what proves the search rather than just the choice.
- The backward-seek case fails without the symmetric reopen.
- On the TV: subtitles present from the first spoken line on both a fresh start and a resume.
