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

**Corrected on 2026-12-24.** The first table here compared Advanced with
itself: the run script's own loop variable replaced the mode it was given,
so both runs had the switch on, and the conclusion drawn from it, that the
strip adds no frames, was wrong. The script was fixed while the
[larger transitions](animation-larger.md) were measured, and the figures
below are from those runs, in a build that also holds the larger
transitions.

| Row | Transparency | Frames per repetition, Advanced and Standard | Paint, Advanced | Paint, Standard |
| --- | --- | --- | --- | --- |
| Strip opening | On | 10 and 2 | 12.09 / 13.74 / 13.97 | 10.79 / 12.61 / 12.61 |
| Strip closing | On | 10 and 2 | 12.27 / 12.98 / 13.02 | 11.91 / 13.34 / 13.34 |
| Strip opening | Off | 10 and 2 | 12.89 / 13.70 / 14.18 | 11.64 / 13.19 / 13.19 |
| Strip closing | Off | 10 and 2 | 12.43 / 12.93 / 13.11 | 11.73 / 13.59 / 13.59 |
| Highlight | On | 24 and 14 | 2.59 / 3.55 / 7.16 | 2.77 / 6.23 / 6.89 |
| Highlight | Off | 24 and 15 | 2.92 / 3.89 / 8.31 | 3.11 / 8.07 / 8.26 |
| Chat scrolled by the wheel, for scale | On | - | 10.71 / 12.71 / 13.81 | 10.93 / 13.22 / 13.75 |

- **The strip adds about eight repaints of the chat** each time it opens or
  closes. With the switch off a reply repaints the chat twice. One of the
  added frames costs 3% to 17% more than Standard's own frame or a frame of
  scrolling the chat, and in this Debug build each is longer than
  one frame of the 120 Hz display, as a frame of scrolling the chat is.
- **The highlight** runs about 300 ms on the spring against 180 ms, so it
  paints about ten more frames; one of its frames costs no more than
  Standard's.
- The tabs, the button and the counter repaint only themselves and were not
  timed.

**Left open for the user.** The roadmap says that a strip costing more than
the budget lets the chat take its final size at once, with only the strip
moving. The budget is still the provisional one, since a Release build
cannot be measured here, and by its Debug stand-in, "no dearer than today's
frame of a like area", the strip is over by the 3% to 17% above. The strip
was left as built: it follows the switch, and the simpler version makes the
card jump to its new height first. A Release measurement, or the user's
look, decides between the two.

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

## Fast clicking, 2026-12-26

Built and checked. On 2026-12-27, after trying the optimised build, the user
said the lag is still there and that more speed would not help; from a
[moving mockup](../polish-references/selection-press/README.md) of other
ways to answer a click they chose the
[glide that starts on press](#glide-on-press-2026-12-27). The user reported that the
highlight is too slow when chats are clicked quickly, with a screen
recording of the released build.

Read frame by frame at 30 frames a second, the recording shows a click
about every 200 ms and the highlight clearly on the clicked chat about
280 ms after the press, so it trails by one chat. Three things add up:

- about 100 ms between the press and the chat opening, which is the mouse
  button being held and is unchanged;
- about 130 ms of movement, because the spring is soft and each busy frame
  while a chat loads counted for 20 ms at most;
- the press ripple, which was painted over the highlight and hid it for the
  200 ms it takes to fade.

What changed:

- A move that starts within 500 ms of the one before is a quick one: the
  spring is three times stiffer (84 radians a second) and late frames count
  in full. With Advanced off the glide takes 70 ms in place of 180 ms. A
  first click, or a click after a pause, moves as before. The folder list
  and the small tabs share the code and behave the same.
- The press ripple is not painted where the open chat's highlight is, so the
  highlight shows as soon as it arrives. A pressed chat that is already open
  shows no ripple.

![Before and now, 150 ms after the second of two fast clicks](images/selection-fast-clicks/second-click-150ms.png)

How it was checked: the unit test, and a disposable `-testagent` scenario in
the real app with a hidden window, offline, with made-up chats, launched
with Advanced on and off. The same scenario was also built with both
changes switched off, to see that it tells the two apart. Debug build, 100%.

| Row | Now, Advanced | Now, Standard | Before, Advanced | Before, Standard |
| --- | --- | --- | --- | --- |
| Unit test | Pass: `test_window_material`, 667 checks | - | - | - |
| Runs | Pass: 13 checks | Pass: 12 checks | 5 of 13 fail | 5 of 12 fail |
| First click after a pause, 5 chats away, 200 ms later | 39 px short, as before | 6 px short | 44 px short | 7 px short |
| Second click, 100 ms later | 75% of the way | 84% | 17% | 42% |
| Second click, 200 ms later | On the chat | On the chat | 42 px short | 8 px short |
| Third click, 9 chats away, 200 ms later | On the chat | On the chat | 65 px short | 10 px short |
| A pressed chat while the highlight is on its way | Shows its ripple | The same | The same | The same |
| The pressed chat 150 ms after a second fast click | 57 of 60 px are the highlight | 60 of 60 | 0 of 60: the ripple covers it | 0 of 60 |
| Where it ends | On the chat pressed | The same | The same | The same |

Not verified: a signed-in account with real chats in the optimised build,
where the recording was made; the folder list and the small tabs in quick
moves; other scales. The app links here only with the speech file held at
the old library's calls for the test build, as the libraries are not
rebuilt for 7.5.4.

## Glide on press, 2026-12-27

Built and checked; the feel in the optimised build is the user's to judge.
From the [moving mockup](../polish-references/selection-press/README.md)
the user chose "B. Glide starts on press".

A chat opens when the mouse button comes up, about 100 ms after it goes
down. Until now the highlight waited for that and the pressed chat showed a
grey ripple, so grey came first and blue second however fast the highlight
moved. Now, in the chat list:

- The highlight starts to glide to a chat the moment the left button goes
  down on it, and the chat shows no ripple. The glide takes 120 ms; with
  Advanced on it is a spring of 40 radians a second. Late frames count in
  full, so it lands while the chat loads.
- When the button comes up the chat opens and the highlight is there or
  finishes its way; it does not start again.
- While the button is held the highlight waits on the pressed chat, which is
  not open yet. If the press does not open that chat (a drag starts, the
  chat preview opens) it glides back. If another chat opens while the
  button is held, it follows that chat. In the first build a press also
  went back when the pointer had left the pressed chat by the time the
  button came up; [that changed](#clicks-that-slide-off-2026-12-27) the
  same day.
- Left alone, with the ripple as before: a press with Ctrl, Shift, Alt or
  the Windows key, the other mouse buttons, forums, the archive, a userpic
  with a story ring, the chat that is already open, search results, and the
  list while no open chat is shown in it. The folder list and the small
  tabs are unchanged, and so is a chat opened without the mouse.
- The grey hover fill of a row is not painted under the highlight, so the
  highlight has the same shade on the pressed chat as on the open one.

![The highlight about 50 ms and 130 ms after the press, and while held](images/selection-press/press-hold.png)

How it was checked: the unit test, and a disposable `-testagent` scenario in
the real app with a hidden window, offline, with made-up chats, launched
with Advanced on and off. Debug build, 100%, day theme. One Standard run
failed because keys typed on the desktop reached the test window and left a
draft, which moved a chat to the top of the list; the rerun passed.

| Row | Advanced | Standard |
| --- | --- | --- |
| Unit test | Pass: `test_window_material`, 671 checks | - |
| Runs | Pass: 28 checks | Pass: 27 checks |
| Button down on a chat 5 away, 54 ms later | 64% of the way | 83% |
| The same, 132 ms later | 97% | On the chat |
| Still held, 400 ms later | On the chat; the chat is not open | The same |
| The pressed chat while the highlight is on its way | Hover fill only, no ripple | The same |
| Button up | The chat opens; the highlight is on it in the first frame and stays | The same |
| A press dropped by leaving the list, 42 ms later (first build only) | 87% of the way back | 94% |
| The same, 500 ms later | On the open chat; no other chat opened | The same |
| Three clicks 100 ms apart, 100 ms after each | 93%, 91% and 90% of the way | 99% or more each |
| Where they end | On the last chat clicked, which is open | The same |
| Another chat opened while the button is held | The highlight goes to that chat and stays there after the press is dropped | The same |

Not verified: a signed-in account with real chats in the optimised build,
which is where the lag was seen; a real mouse, where the button is held for
about 100 ms and the glide has that long before the chat starts to load (the
test's clicks press and release at once); a press dropped by a real drag;
forums, the archive and story rings, which were read and not run; night
theme and the translucent window; other scales.

## Clicks that slide off, 2026-12-27

Built and checked; not yet tried by the user. After installing the
published beta23 the user sent a second recording: "if we click fast on 3+
chats our blue selector is jump on random chat, need to fix it".

The recording (3.3 s, 30 frames a second, kept out of the repository) shows
four clicks in a row, over about 0.7 s, that open no chat. In each the
pointer slid 20 to 40 px onto the neighbouring chat while the button was
down, about 130 to 170 ms; in one it went far enough to start dragging the
chat. Telegram counts neither as a click: a chat opens only if the pointer
is still on it when the button comes up and no drag began. The glide on
press had already taken the highlight to the pressed chat, so each time it
went there and then back to the open chat.

The user asked for the jumping to be fixed. How it is fixed is the
implementer's choice and waits for the user's look. For a press that
started the glide:

- When the button comes up the pressed chat opens, wherever the pointer is
  by then, unless a drag began.
- A drag of the chat, to a folder or to reorder pinned chats, cannot begin
  in the first 250 ms after the press (`kPressGlideClickTime`). After that
  it begins as before, once the pointer is 30 px away, and the highlight
  glides back to the open chat.

This changes what a click does, not only how it looks: before, a click that
slid off its chat did nothing. A press that does not start the glide is
unchanged, and so are the other lists.

Checked with the same disposable scenario as above, with one more step and
the dropped press redone as a drag: Debug build, hidden window, made-up
chats, 100%, day theme.

| Row | Advanced | Standard |
| --- | --- | --- |
| Runs | Pass: 32 checks | Pass: 31 checks |
| Press near the bottom of a chat, slide 20 px onto the next one, release 100 ms later | The pressed chat opens; the highlight stays on it | The same |
| Press, slide a whole row (62 px) at once, release 100 ms later | The pressed chat opens; the highlight stays on it | The same |
| Three such clicks in a row, 150 ms apart | Each opens its chat; the highlight ends on the last one | The same |
| Held 350 ms, then moved 45 px: a drag begins. 40 ms later | 86% of the way back | 93% |
| The same, 500 ms later | On the open chat; no other chat opened | The same |

Not verified: a real mouse and a signed-in account in the optimised build;
a drag to a folder (the made-up account has no folders, so the drag begins
and nothing is carried); reordering pinned chats after the delay, which was
read and not run; other scales and the night theme.
