# Animation baseline (A0)

Date: 2026-12-24. Done as a **Debug** measurement; the Release measurement the
plan asked for is not possible yet and waits for the user (see
[What is missing](#what-is-missing)). Plan:
[animation baseline](../plans/2026-12-24-animation-baseline.md). Roadmap:
[animation plan](../animation-plan.md).

Built on `9eb14c0e8c` with `lib_ui` `2abcc7fd`, no product change. Windows: 11
Pro, build 26300. GPU: NVIDIA GeForce RTX 5080. Display: 2560 by 1440 at
120 Hz. Interface scale: 100% (the display's own scale, DPI 96). Theme: day.

## What this record is for

Every later animation workstream compares its frames with these. Because the
build is Debug, the figures are several times higher than what a user sees.
They are good for one thing: the same row measured again after a change, in
the same build, on the same machine.

## What is missing

- **A Release measurement.** The dependencies in `..\Libraries\win64` were
  prepared with `skip-release`: Qt, OpenSSL, libavif and others exist only as
  Debug libraries, so a Release build compiles and cannot link. Rebuilding
  the dependencies is the user's decision and was not started.
- **The budget for one animated frame.** It stays the provisional 4 ms of
  painting in a Release build. Nothing here confirms or replaces it.
- **Real chats.** The chats are made up and hold text only: no photos,
  stickers or videos.

## How it was measured

A disposable `-testagent` scenario opened the real main window on the
desktop, offline, with 80 made-up chats, one chat of 400 messages and three
folders. It ran each transition five times at real speed and left the first
time out. An application event filter timed every frame: one frame is one
`UpdateRequest` of the main window.

| Figure | Meaning |
| --- | --- |
| Frames | Frames per repetition |
| Paint | Time inside the widgets' paint events of one frame |
| Frame | The whole frame: paint, Qt's own work and the hand-over to Windows |
| Gap | From the start of one frame to the start of the next |
| Late | The share of Gaps over 12.5 ms, one and a half refresh periods |
| Area | The median painted share of the window |
| Action | How long the call that starts the transition takes before any frame |

Times are milliseconds. Paint, Frame and Gap are median / 95th percentile /
largest; Action is median / largest. Every setup was launched twice; the last
column is the Paint of the second launch. No row's median differed by more
than 25% between the two, so no third launch was needed.

Two things an offline session animates for ever were hidden, because they
repainted on every tick: the spinner in the chat's top bar, with the bar
itself, and the "connecting" mark at the bottom left. The scenario checks
that nothing paints while the window rests, before the rows, in settings and
after the last row.

## Rows

| Row | Transition |
| --- | --- |
| `dialog-open`, `dialog-close` | A small box over the window |
| `settings-open`, `settings-close` | The settings layer |
| `section-forward`, `section-back` | A screen change in the chat column |
| `bar-close`, `bar-open` | A 136 px section that folds in notification settings |
| `glide` | Another chat is opened: the highlight glides and the chat appears |
| `tab` | Another folder is chosen; the chat list is painted again |
| `list-scroll`, `chat-scroll` | 30 wheel notches, one every 33 ms |

### Transparency on, 1280 by 800

Launches: `material=1 size=1280x825 dpr=1 exposed=1 minimized=0 active=1 locked=0 refresh=120`; `material=1 size=1280x825 dpr=1 exposed=1 minimized=0 active=1 locked=0 refresh=120`

| Row | Frames | Paint | Frame | Gap | Late | Area | Action | Paint, other launch |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `dialog-open` | 14 | 16.23/17.74/18.59 | 16.75/18.55/19.43 | 17.06/18.87/20.07 | 100.0% | 97.0% | 4.79/4.92 | 16.11/17.20/17.50 |
| `dialog-close` | 30 | 2.29/17.39/18.54 | 2.72/17.91/19.06 | 9.05/18.50/19.36 | 44.9% | 2.6% | 2.10/2.14 | 2.26/16.66/18.41 |
| `settings-open` | 22 | 16.74/20.08/20.96 | 17.24/21.48/21.95 | 17.55/21.83/23.45 | 66.7% | 97.0% | 33.72/33.73 | 16.66/20.20/20.57 |
| `settings-close` | 30 | 2.26/17.42/19.83 | 2.71/18.05/20.36 | 8.81/18.83/22.48 | 44.4% | 2.6% | 9.73/9.97 | 2.21/17.33/18.58 |
| `section-forward` | 43 | 1.05/4.89/7.24 | 1.45/5.47/8.09 | 8.33/9.71/20.96 | 1.8% | 64.5% | 92.72/92.87 | 1.03/5.15/7.83 |
| `section-back` | 45 | 1.65/4.98/14.85 | 1.96/5.51/15.61 | 8.45/12.20/18.17 | 3.4% | 64.5% | 102.54/103.50 | 1.73/4.94/15.62 |
| `bar-close` | 15 | 6.34/6.92/7.03 | 7.10/7.75/7.84 | 8.69/9.51/16.02 | 1.8% | 26.4% | 0.03/0.05 | 6.44/6.95/7.20 |
| `bar-open` | 15 | 6.57/6.95/7.03 | 7.29/7.79/7.84 | 8.77/9.49/16.21 | 1.8% | 26.4% | 0.12/0.12 | 6.65/6.97/7.06 |
| `glide` | 19 | 2.85/6.06/7.52 | 3.21/6.94/8.46 | 8.51/20.74/23.36 | 12.5% | 16.1% | 78.25/78.94 | 2.87/6.09/6.86 |
| `tab` | 2 | 4.70/5.62/5.62 | 5.00/5.97/5.97 | 197.45/357.81/357.81 | 100.0% | 28.4% | 1.26/1.36 | 4.53/5.58/5.58 |
| `list-scroll` | 39 | 5.01/5.47/6.03 | 5.28/5.75/6.29 | 33.03/52.19/108.61 | 78.8% | 28.4% | 0.36/0.37 | 4.88/5.40/5.67 |
| `chat-scroll` | 46 | 10.66/12.15/14.23 | 10.97/12.48/14.92 | 18.10/48.39/109.04 | 86.0% | 55.1% | 0.37/0.37 | 11.59/12.86/13.60 |

### Transparency off, 1280 by 800

Launches: `material=0 size=1280x825 dpr=1 exposed=1 minimized=0 active=1 locked=0 refresh=120`; `material=0 size=1280x825 dpr=1 exposed=1 minimized=0 active=1 locked=0 refresh=120`

| Row | Frames | Paint | Frame | Gap | Late | Area | Action | Paint, other launch |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `dialog-open` | 13 | 17.68/19.62/20.05 | 18.39/20.44/21.63 | 18.58/20.78/22.05 | 100.0% | 97.0% | 5.08/5.10 | 17.94/20.24/20.79 |
| `dialog-close` | 29 | 2.34/19.64/20.65 | 2.75/20.36/21.46 | 8.98/20.89/21.76 | 42.9% | 2.6% | 2.02/2.08 | 2.28/20.02/20.41 |
| `settings-open` | 20 | 18.49/21.77/23.69 | 19.05/22.64/25.39 | 19.41/24.73/25.73 | 64.1% | 97.0% | 33.95/35.03 | 18.34/21.72/23.18 |
| `settings-close` | 29 | 2.25/20.21/20.81 | 2.65/21.05/21.64 | 8.74/21.62/21.98 | 42.3% | 2.6% | 10.65/11.03 | 2.21/19.48/21.07 |
| `section-forward` | 44 | 0.67/4.08/9.16 | 1.07/4.57/10.68 | 8.37/9.79/14.74 | 1.2% | 64.5% | 91.85/92.86 | 0.72/4.15/9.46 |
| `section-back` | 47 | 1.26/4.02/14.73 | 1.56/4.58/15.73 | 8.36/9.64/16.76 | 2.7% | 64.5% | 102.60/103.23 | 1.31/4.49/16.42 |
| `bar-close` | 14 | 7.37/7.87/8.29 | 8.12/8.69/9.16 | 9.69/10.36/10.85 | 0.0% | 26.4% | 0.03/0.04 | 7.48/8.04/8.07 |
| `bar-open` | 14 | 7.53/7.91/8.23 | 8.28/8.67/8.99 | 9.65/10.39/10.52 | 0.0% | 26.4% | 0.13/0.21 | 7.44/7.95/9.09 |
| `glide` | 20 | 3.55/4.45/8.86 | 3.89/5.07/10.00 | 8.51/15.48/16.52 | 12.8% | 16.1% | 77.17/79.25 | 3.87/4.83/8.98 |
| `tab` | 2 | 6.26/7.34/7.34 | 6.84/7.64/7.64 | 181.32/374.15/374.15 | 100.0% | 28.4% | 1.25/1.30 | 5.79/7.14/7.14 |
| `list-scroll` | 39 | 1.03/1.55/9.38 | 1.27/2.10/9.67 | 32.76/51.15/115.86 | 77.8% | 28.4% | 0.26/0.56 | 1.04/1.31/7.80 |
| `chat-scroll` | 51 | 10.53/12.24/13.10 | 10.84/12.65/13.71 | 15.91/47.88/52.76 | 73.9% | 55.1% | 0.34/0.36 | 10.49/12.40/14.23 |

### Transparency on, maximized

Launches: `material=1 size=2560x1392 dpr=1 exposed=1 minimized=0 active=1 locked=0 refresh=120`; `material=1 size=2560x1392 dpr=1 exposed=1 minimized=0 active=1 locked=0 refresh=120`

| Row | Frames | Paint | Frame | Gap | Late | Area | Action | Paint, other launch |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `dialog-open` | 9 | 28.86/31.04/31.88 | 29.82/32.19/33.42 | 30.08/31.97/33.77 | 100.0% | 98.3% | 4.90/5.16 | 28.61/31.27/32.53 |
| `dialog-close` | 24 | 3.66/30.01/32.04 | 4.06/30.93/33.11 | 8.76/31.37/33.43 | 34.8% | 1.6% | 2.26/2.66 | 3.67/29.93/31.75 |
| `settings-open` | 14 | 29.25/33.21/33.52 | 30.25/34.75/35.51 | 30.99/35.09/35.92 | 69.2% | 98.3% | 32.65/33.98 | 29.25/33.93/34.10 |
| `settings-close` | 24 | 3.63/29.83/31.02 | 4.04/30.76/32.04 | 8.61/32.03/32.89 | 34.8% | 1.6% | 9.63/10.04 | 3.64/30.23/31.63 |
| `section-forward` | 42 | 2.02/2.80/12.34 | 2.46/3.59/14.00 | 8.46/9.76/24.08 | 4.3% | 66.1% | 102.55/103.13 | 1.98/2.86/11.74 |
| `section-back` | 39 | 2.97/9.88/20.43 | 3.41/11.51/21.38 | 8.48/13.89/22.54 | 6.6% | 66.1% | 118.67/119.12 | 2.96/10.01/21.10 |
| `bar-close` | 12 | 9.38/10.22/10.37 | 10.32/11.27/11.49 | 12.24/13.08/13.37 | 23.8% | 14.0% | 0.04/0.04 | 9.10/10.06/10.46 |
| `bar-open` | 11 | 9.70/10.09/10.23 | 10.66/11.10/11.21 | 12.54/12.98/13.25 | 56.1% | 14.0% | 0.16/0.17 | 9.46/10.06/10.15 |
| `glide` | 18 | 3.03/10.48/11.99 | 3.40/12.25/13.81 | 8.62/25.14/28.28 | 22.1% | 9.7% | 76.06/78.68 | 2.94/9.88/10.28 |
| `tab` | 2 | 8.37/9.16/9.16 | 8.84/9.69/9.69 | 207.17/290.11/290.11 | 100.0% | 29.9% | 1.35/1.40 | 8.39/9.28/9.28 |
| `list-scroll` | 40 | 8.18/8.90/9.40 | 8.51/9.28/9.95 | 32.72/49.33/101.38 | 76.6% | 29.9% | 0.37/0.57 | 8.31/9.00/9.26 |
| `chat-scroll` | 36 | 19.00/20.44/23.77 | 19.48/21.08/24.34 | 33.05/50.91/62.31 | 90.8% | 60.5% | 0.35/0.36 | 18.90/20.04/20.64 |

### Transparency off, maximized

Launches: `material=0 size=2560x1392 dpr=1 exposed=1 minimized=0 active=1 locked=0 refresh=120`; `material=0 size=2560x1392 dpr=1 exposed=1 minimized=0 active=1 locked=0 refresh=120`

| Row | Frames | Paint | Frame | Gap | Late | Area | Action | Paint, other launch |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `dialog-open` | 8 | 31.64/34.58/34.79 | 32.68/36.19/36.33 | 32.99/37.14/201.94 | 100.0% | 98.3% | 5.40/5.54 | 31.24/33.59/37.70 |
| `dialog-close` | 23 | 3.65/34.17/34.69 | 4.05/35.19/35.83 | 8.59/35.78/36.20 | 33.3% | 1.6% | 2.21/2.25 | 3.68/31.96/36.03 |
| `settings-open` | 13 | 31.85/36.68/38.04 | 33.00/38.78/40.15 | 33.35/39.23/40.57 | 66.7% | 98.3% | 34.10/34.47 | 31.87/37.29/38.17 |
| `settings-close` | 23 | 3.68/33.43/35.55 | 4.09/34.46/36.87 | 8.64/35.24/37.37 | 33.3% | 1.6% | 10.29/10.61 | 3.69/32.50/34.41 |
| `section-forward` | 42 | 1.41/2.16/14.28 | 1.82/3.06/16.00 | 8.41/9.66/16.81 | 4.8% | 66.1% | 104.00/106.03 | 1.43/2.27/15.14 |
| `section-back` | 40 | 2.20/12.05/20.34 | 2.68/13.73/21.27 | 8.47/14.60/22.16 | 7.7% | 66.1% | 116.74/120.29 | 2.23/12.33/20.30 |
| `bar-close` | 10 | 11.47/12.16/12.36 | 12.42/13.26/13.40 | 14.32/15.34/15.48 | 100.0% | 14.0% | 0.03/0.04 | 11.51/12.75/13.02 |
| `bar-open` | 10 | 11.35/12.14/12.21 | 12.32/13.16/13.19 | 14.20/15.08/15.32 | 100.0% | 14.0% | 0.15/0.16 | 11.84/12.15/12.57 |
| `glide` | 20 | 4.03/14.35/14.62 | 4.40/16.21/16.49 | 8.50/17.66/26.30 | 13.3% | 9.7% | 76.81/77.97 | 3.66/12.93/14.38 |
| `tab` | 2 | 10.50/12.22/12.22 | 11.06/12.76/12.76 | 243.37/358.64/358.64 | 100.0% | 29.9% | 1.30/1.40 | 10.81/11.90/11.90 |
| `list-scroll` | 40 | 1.39/1.82/14.06 | 1.71/2.52/14.65 | 32.71/48.21/138.30 | 75.8% | 29.9% | 0.38/0.40 | 1.40/1.82/13.98 |
| `chat-scroll` | 36 | 18.87/20.21/21.70 | 19.38/20.74/22.22 | 46.05/49.59/60.58 | 90.8% | 60.5% | 0.42/0.43 | 18.92/20.43/21.08 |

### Hand-over

Frame minus Paint, for the rows that paint a small part of the window, in the
first launch.

| Setup | Row | Hand-over, 95th percentile | Paint, 95th percentile |
| --- | --- | --- | --- |
| on-1280 | `glide` | 0.89 | 6.06 |
| on-1280 | `tab` | 0.36 | 5.62 |
| on-1280 | `bar-open` | 0.86 | 6.95 |
| on-1280 | `bar-close` | 0.81 | 6.92 |
| off-1280 | `glide` | 0.64 | 4.45 |
| off-1280 | `tab` | 0.58 | 7.34 |
| off-1280 | `bar-open` | 0.85 | 7.91 |
| off-1280 | `bar-close` | 0.83 | 7.87 |
| on-max | `glide` | 1.77 | 10.48 |
| on-max | `tab` | 0.57 | 9.16 |
| on-max | `bar-open` | 1.09 | 10.09 |
| on-max | `bar-close` | 1.04 | 10.22 |
| off-max | `glide` | 1.86 | 14.35 |
| off-max | `tab` | 0.56 | 12.22 |
| off-max | `bar-open` | 1.11 | 12.14 |
| off-max | `bar-close` | 1.03 | 12.16 |

## Findings

- **Painting is the cost; the hand-over is small.** Frame minus Paint stays
  under 0.9 ms at 1280 by 800 and under 1.9 ms maximized.
- **A fade over the whole window is the most expensive thing measured.**
  Opening a box or settings repaints 97% of the window on every frame of the
  fade: 16 to 18 ms a frame at 1280 by 800 and 29 to 32 ms maximized, which
  leaves 8 to 14 frames where the timer offers about 24. Closing costs the
  same for the frames of its fade.
- **A screen change is cheap to animate and slow to start.** Its frames take
  0.7 to 3 ms, because it slides two pictures. The call that builds the new
  screen takes 92 to 119 ms before the first frame. Opening a chat takes
  about 77 ms the same way.
- **Transparency makes the chat list five to six times dearer to scroll.**
  5.0 against 1.0 ms at 1280 by 800, 8.2 against 1.4 ms maximized, for the
  same painted area. Scrolling a chat costs the same with and without it.
- **A folding section repaints its whole layer.** 6 to 12 ms a frame for a
  136 px section.
- **Choosing a folder shows two frames.** The list is painted again at once;
  nothing moved in between in this setup.

## The timer question

The plan's rule: a row is uneven when more than 5% of its Gaps are longer
than 12.5 ms while its Frame's 95th percentile is under 8.3 ms.

- **Even:** `section-forward` in all four setups, and `section-back` and the
  folding section at 1280 by 800. Their median Gap is 8.3 to 9.7 ms, close
  to the engine's own tick, and at most 4.8% of Gaps are late.
- **Uneven by the rule:** `glide` at 1280 by 800, with 12 to 13% of Gaps late
  and a Frame 95th percentile of 5 to 7 ms. The late Gaps sit where the new
  chat is built, which is work outside painting that a Debug build inflates.
  This build cannot tell that work from the timer.
- **Outside the rule:** `tab` has two frames, and the wheel rows follow the
  wheel's notches.
- **Not decided by the rule:** every other row. Their frames cost more than
  8.3 ms here, so cost explains their Gaps.

No timer was changed. The question stays open for the Release measurement.

## What the next workstreams use

- **Before and after, in Debug.** A workstream that changes a row measures
  the same row again with the same scenario and compares with the tables
  above.
- **A working limit for new movement, in Debug only.** A frame of new
  movement may cost no more than today's 95th percentile for a like area:
  6.1 ms for the glide (16% of the window) and 7.0 ms for the folding section
  (26%), with transparency on at 1280 by 800. This is the plan's fallback
  rule; it is not the budget.

## Limits

- **Debug.** Unoptimized code and Qt's debug libraries.
- **The observer costs time.** `-testagent` turns on debug logging, and the
  filter sends each paint event a second time through the application. The
  figures are upper bounds.
- **Paint rhythm is not the display.** Windows composes the frame after the
  hand-over. A Gap is the rhythm of painting.
- **No top bar in the chat.** It was hidden with its spinner, so the chat
  rows leave its paint out.
- **Wheel rows are paced by the wheel.** A notch comes every 33 ms, so their
  Late column says nothing about the timer.

## Evidence

Logs and one line per frame are in the ignored `.ai\a0\captures\`, in
`a-<setup>` and `b-<setup>`: `test_log.txt` and `frames.csv`. The scenario is
`.ai\a0\scenario-baseline.cpp`; `.ai\a0\summary.py a,b` prints the tables.
All eight launches passed their 29 checks.
