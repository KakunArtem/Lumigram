# Small new movement checks (A3)

Date: 2026-12-24. Done: built and checked; the look waits for the user. Plan:
[small movement](../plans/2026-12-24-animation-small.md). Roadmap:
[animation plan](../animation-plan.md).

Built on `0336905368` with `lib_ui` `895051a2`, plus this change in both
(`a0d7f5d057`, `lib_ui` `11f1948c`). Windows: 11 Pro, build 26300. Display:
2560 by 1440 at 120 Hz. Interface scale: 100%. Debug build.

## What changed

All five follow the "Advanced animations" switch. With the switch off, or
the layout off, each is exactly as before.

- **The highlight of the open chat and of the selected folder** moves on a
  spring. A second click while it moves turns it without losing its speed.
  With the switch off it glides in 180 ms as it did.
- **The selected pill in a row of small tabs** (gift lists, profile gifts,
  stories) glides to the tab that was clicked. It used to jump.
- **The wide pill buttons at the bottom of a chat** (Join, Unmute, Unblock)
  shrink to 97% in 120 ms while held. The label stays where it is.
- **The counter on the round jump button** grows from 80% and fades in over
  150 ms when it appears.
- **The strip above the message field** (reply, edit, forward, link) slides
  open and closed in 150 ms. The chat stays at its bottom on every frame. A
  leaving strip is emptied at once and the composer closes over it.

![The strip 60 ms after a reply was set](images/animation-small/strip-60ms.png)

![The strip open](images/animation-small/strip.png)

## How it was checked

A unit test for the spring's arithmetic and a disposable `-testagent`
scenario in the real app with a hidden window, offline, in fresh profiles.
The scenario reads each movement at chosen moments and was launched three
ways: Advanced on, Advanced off, and the layout off. A second scenario
timed frames in the real window on the desktop, with Advanced on and off.

## Rows

| Row | Advanced | Standard | Layout off |
| --- | --- | --- | --- |
| Unit test | Pass: `test_window_material`, 662 checks | - | - |
| Runs | Pass: 26 checks | Pass: 24 checks | Pass: 17 checks |
| Highlight | Five frames across two clicks lie exactly where the spring's arithmetic puts them: 463, 411, 365, then 292, 225 | The same five frames lie on the 180 ms curve: 405, 346, 298, then 210, 159 | Not painted this way |
| A second click keeps the speed | The first frame after it moved 73 px; from rest it would have moved 40 | Starts again from rest, as before | - |
| Where it ends | On the last chat clicked | The same | - |
| Small tabs | The pill is at 43, 82 and 124 px on its way from 21 to 279 | At 279 from the first frame | At 279 from the first frame |
| Pill button, held | 3% narrower; the edge pixels change in steps over 120 ms; the label does not move; released, it is as under the pointer | The pill keeps its width | Not this kind of button |
| Jump counter | 22%, 64% and 95% of the finished badge at 16, 50 and 100 ms | Finished from the first frame | Finished from the first frame |
| Strip opening | The chat is 34 and 47 px shorter at 50 and 100 ms, on the curve, and at its bottom both times; open, 49 px | 49 px at once | 49 px at once |
| Strip closing | 15 and 2 px left at 50 and 100 ms | Closed at once | Closed at once |
| Strip cancelled on the way | It closes from where it is: 38 px, then 27 | Open, then closed | Open, then closed |

## Cost

Measured like the [baseline](animation-baseline.md): the real window, 1280
by 800, four counted repetitions, the same Debug build with Advanced on and
off. Paint is median / 95th percentile / largest, in milliseconds.

| Row | Transparency | Frames per repetition | Paint, Advanced | Paint, Standard |
| --- | --- | --- | --- | --- |
| Strip opening | On | 10 and 10 | 11.89 / 13.43 / 13.69 | 11.39 / 12.89 / 13.38 |
| Strip closing | On | 9 and 10 | 12.08 / 12.68 / 12.84 | 11.34 / 12.61 / 12.69 |
| Strip opening | Off | 10 and 10 | 12.15 / 13.72 / 13.93 | 12.20 / 13.92 / 13.93 |
| Strip closing | Off | 10 and 10 | 11.71 / 12.45 / 12.50 | 12.33 / 12.79 / 12.79 |
| Highlight | On | 34 and 33 | 2.71 / 3.62 / 7.01 | 2.66 / 3.27 / 7.34 |
| Highlight | Off | 34 and 34 | 3.56 / 4.47 / 9.03 | 3.43 / 4.15 / 8.74 |
| Chat scrolled by the wheel, for scale | On | - | 11.18 / 12.99 / 13.73 | 11.34 / 12.75 / 14.02 |

The strip adds no frames: setting a reply already repaints the chat about
ten times with the switch off, and the moving strip rides on those. One of
its frames costs what a frame of scrolling the chat costs. The spring runs
one frame longer than the glide and paints the same. The tabs, the button
and the counter repaint only themselves and were not timed.

## Review

A fresh reader traced the composer, the glide, the tabs, the button and the
counter and found nothing above minor. Checked and found sound: the strip's
last frame, a reply replaced by an edit, a reply set and cancelled at once,
a chat opened with a draft reply, the composer hidden on the way, the five
screens that own this composer, the chat kept at its bottom or in its
place, the spring with Advanced turned off on the way, and its repaint
area. Two minor points were taken afterwards: the small tabs do not glide
while hidden, and a counter that comes back within 150 ms starts again from
small. Two are left:

- While the small tabs shake in reorder mode, a gliding pill is up to half
  a pixel off its label.
- `SubTabs::setActiveTab` with an empty id writes out of range. This is
  older than this change and no caller does it.

## Changes while building

- The strip moves only when the composer is on screen, so a chat opened
  with a draft reply shows its strip at once.
- The scenario first read the highlight in a column that crosses the edge
  of the userpics and saw it 13 px late. It now picks a column with nothing
  over the highlight; the product code did not change.

## Not verified

- **Other scales.** 100% only. A 3% shrink of a 117 px pill is under 2 px a
  side there.
- **The other screens that use this composer**: topics, comments, scheduled
  messages and the reply field of stories. Read by the reviewer, not run.
- **The folder list's highlight** on the spring. It shares the code that was
  measured in the chat list.
- **The look**, which is the user's to judge.
