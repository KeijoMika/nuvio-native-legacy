## What this fixes

A 404 on a byte range ended the subtitle for the rest of the session. The code read it as a missing file, latched the track as refused, and dropped the document. The fallback it took, handing the track back to the TV, wrote nothing: the file's text tracks never matched the player's list, so they have no track number and `selectTrack` does nothing. The screen stayed empty until the player was reopened.

Measured on a QE65Q80R: 404 near 2.3 GB with the video open on the same link and three extra connections up, after the scan had pulled 36 MB/min against a 38 MB/min stream. The scan reads the file a second time alongside playback, and the CDN node was refusing the extra connection, not reporting a missing file.

## What it does

A 404 or 410 with the video open on that url is now the same brake the code already applied to 403: drop to one extra connection and keep trying. Without the video open it stays permanent, because then nothing proves the file is there.

The brake needs a floor: on the last connection the 404 is definitive again, so a genuinely gone file costs two requests instead of an endless 2/5/15/30/60 s ladder.

A track with no player number is never handed back to the TV. The app keeps drawing what it collected, retries in 60 s, and says on screen that the server refused.

## Evidence

- `tests/mkvass_404.sh`: three phases. With the video open a 404 is not definitive and takes the brake; without it, it is. Phase 3 fails without the floor: five requests and `NOGO_REDE` instead of two and `NOGO_HTTP`.
- `tests/faixas_sem_tv.sh`: a file-only track keeps its document and retries; a track with a player number keeps the old path.
- On the TV: no subtitle loss across a session where the same range was refused.
