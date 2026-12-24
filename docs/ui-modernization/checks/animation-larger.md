# Larger transitions checks (A4)

Date: 2026-12-24. Done: built and checked; the look waits for the user. Plan:
[larger transitions](../plans/2026-12-24-animation-larger.md). Roadmap:
[animation plan](../animation-plan.md).

Built on `60380458b8` with `lib_ui` `11f1948c`, plus this change in both
(`b872760f6d`, `7fd153eba8`, `lib_ui` `ac4ca98b`) and the review's fixes
(`2f9007b0f4`, `d617f9fd6d`, `lib_ui` `10089168`). Windows: 11 Pro, build
26300. Display: 2560 by 1440 at 120 Hz. Interface scale: 100%. Debug build.

## What changed

All three follow the "Advanced animations" switch. With the switch off, or
the layout off, each is exactly as before.

- **A dialog** grows from 96% to its size as it fades in, and shrinks back
  as it fades out. A dialog closed while it opens turns back without a
  jump. Only boxes; the Settings layer, the photo editor and every other
  layer are as they were.
- **A chat that changes its place in the list** slides there in 200 ms, and
  the chats between make room. One move at a time; a move that arrives
  during another lands both at once. Only when both places are in view and
  the list is not being scrolled or dragged.
- **Going forward to a screen or back**, in a translucent window: the old
  screen fades out in 100 ms and the new one moves 24 px and fades in over
  200 ms. In an opaque window the screens slide as before; see
  [the decisions](#each-candidates-yes-or-no). So do chats that keep their
  wallpaper in a translucent window, and the column of topics beside the
  chat list; see [the review](#review).

![A chat on its way up the list, 60 ms after a new message](images/animation-larger/list-move-60ms.png)

![Going forward to another chat, first frame](images/animation-larger/screen-1.png)

![Going forward to another chat, second frame](images/animation-larger/screen-2.png)

## How it was checked

A disposable `-testagent` scenario in the real app with a hidden window,
offline, in fresh profiles. It reads each movement at chosen moments and
was launched seven ways: Advanced on, Advanced off and the layout off in an
opaque window; Advanced on and off in a translucent one; and the same two
in a translucent window whose chats keep their wallpaper. A second
scenario timed frames in the real window on the desktop.

## Rows

| Row | Advanced | Standard | Layout off |
| --- | --- | --- | --- |
| Runs, opaque window | Pass: 21 checks | Pass: 22 checks | Pass: 22 checks |
| Runs, translucent window (the screen change only) | Pass: 8 checks | Pass: 8 checks | - |
| Runs, translucent window, chats keep their wallpaper | Pass: 8 checks | Pass: 8 checks | - |
| Dialog opening | 316 px wide when 62% shown and 320 px when 95% shown, of 320: the size follows the fade | 320 px in every frame | 320 px in every frame |
| Dialog closed on the way | 316, 314, 310 px: it turns back from where it is | 320 px, then gone | 320 px, then gone |
| Dialog closed | Nothing is left of it | The same | The same |
| A layer that is not a box, opening | 320 px of 320 while 48% and 83% shown: it keeps its size | The same | The same |
| Chat moved up seven places | The moved row is 183 px from its place at 50 ms and 29 px at 120 ms; the last row between has 26 px and 4 px left to go. Both on the curve | In its place from the first frame | In its place from the first frame |
| One row painted alone during the move | Equals the same row in the whole list's paint | The same | The same |
| Rows below the move | Untouched in every frame | The same | The same |
| A move during a move | Both land at once | - | - |
| Screen forward, translucent | The new screen is 13 px and then 6 px from its place, as the curve says, and the old one stands still while it fades | The slide | - |
| Screen back, translucent | 13 px and then 5 px from its place on the other side | The slide | - |
| Screen forward and back, opaque | The slide | The slide | The slide |
| Screen forward and back, translucent, chats keep their wallpaper | The slide | The slide | - |
| Back on the first screen | It is as it was before | The same | The same |

## Cost

Measured like the [baseline](animation-baseline.md): the real window, 1280
by 800, four counted repetitions, the same Debug build with Advanced on and
off. Only the transition's own frames are counted. Paint is median / 95th
percentile, in milliseconds; the last column is all the painting of one
transition.

| Row | Transparency | Frames, Advanced and Standard | Paint, Advanced | Paint, Standard | One transition, Advanced and Standard |
| --- | --- | --- | --- | --- | --- |
| Dialog opening | On | 13 and 14 | 17.21 / 19.46 | 16.80 / 17.92 | 233 and 237 ms |
| Dialog closing | On | 9 and 9 | 17.11 / 19.78 | 16.70 / 18.43 | 152 and 151 ms |
| Dialog opening | Off | 12 and 13 | 19.18 / 21.31 | 18.50 / 20.68 | 234 and 238 ms |
| Dialog closing | Off | 8 and 8 | 19.03 / 21.70 | 18.37 / 19.55 | 149 and 151 ms |
| Chat move | On | 25 and 1 | 2.26 / 3.31 | 2.70 / 3.34 | 59 and 3 ms |
| Chat move | Off | 23 and 1 | 0.21 / 3.71 | 3.31 / 3.33 | 15 and 3 ms |
| Screen forward | On | 25 and 30 | 4.71 / 5.66 | 4.18 / 5.68 | 93 and 97 ms |
| Screen back | On | 24 and 29 | 1.84 / 7.55 | 1.58 / 6.14 | 62 and 70 ms |
| Screen forward, before it was limited | Off | 25 and 30 | 3.44 / 8.48 | 1.65 / 6.96 | 103 and 62 ms |
| Screen back, before it was limited | Off | 25 and 30 | 2.88 / 10.25 | 1.26 / 7.88 | 93 and 63 ms |

## Each candidate's yes or no

- **Dialog: yes.** One frame costs 2% to 4% more than Standard's, and a
  whole opening costs the same.
- **Chat move: yes.** One frame costs no more than the one repaint a move
  causes today. A move now repaints the rows between the two places about
  24 times in place of once: 14% of the window here, 2 to 3 ms each, none
  longer than a frame of the display.
- **Screen change: yes in a translucent window, no in an opaque one.**
  - In a translucent window a frame costs 13% more going forward and 16%
    more going back, at the median: 0.5 and 0.3 ms. The change is 40 ms
    shorter, so a whole transition paints 5% and 12% less than the slide.
    That is taken as not dearer than the slide. The 16% is over the plan's
    15% line by itself and is written here for that reason.
  - In an opaque window the slide copies two pictures side by side, which
    is very cheap, and a fade blends one over the other: a frame cost twice
    the slide's and a whole transition one and a half times. The roadmap's
    rule is that the screen change must come out cheaper than the slide, so
    there it was taken out: an opaque window keeps the slide. A Release
    measurement could reopen this.

## Seen in the frames

While two chats cross-fade, what they share, the title bar's second line
and the message field's placeholder, shows twice a few pixels apart for
about 100 ms. The slide moves the same things across the whole width. It
is for the user's look to say whether it reads as a blur or as a fault.

## Changes while building

- **The screen change was limited to the translucent window** after the
  measurement, as above.
- **The first cost runs compared Advanced with itself.** The run script's
  own loop variable replaced the mode it was given. Fixed; every figure
  above is from runs after the fix. The same fault had reached the
  [small movement record](animation-small.md#cost), which is corrected.
- **The first chat-move timing measured nothing.** Opening chats further
  down had scrolled the list, so the moved chat's new place was out of view
  and the move was instant, as designed. The scenario now scrolls the list
  to its top first.
- **The scenario's check of the screen change** first compared frames with
  a model of the fade over an opaque background. It now finds where the new
  screen's edges are in a frame, and that the old screen stands still.

## Review

One fresh reader read the three changes against the code around them. Two
points were above minor; each got a check that failed first.

- **A chat that keeps its wallpaper in a translucent window.** Both
  pictures are opaque there, so the cross-fade let about a fifth of the
  surface under them show through for a moment. The check read the short
  move where the slide was wanted. Now the two chat screens ask for the
  short move only when the chat surface is translucent.
- **The scale reached every layer, not only boxes**: the photo editor, the
  key legend, layers of other windows. The check opened a layer that is not
  a box and read 314 px of 320. Now only a box scales.

Minor points taken:

- The slide of a moved chat stops when the list is unfrozen or another
  list is shown, and a row leaving the list at the same time no longer
  shifts it.
- The column of topics keeps the slide, since it closes by the slide.
- A caller that sets its own duration keeps the slide.
- The new source file is in its alphabetical place in the build list.

Minor points left:

- For 120 ms after a move ends, the next move is instant: the list counts
  as scrolling for that long.
- The message field's panel stands still while its content arrives 24 px
  off, as it stands still under the slide.
- The box shrinks around the middle of the box with its shadow, which is
  under a pixel from the middle of the box.

## Not verified

- **Other scales.** 100% only.
- **A burst of new messages.** Two moves 60 ms apart were run; a real burst
  was not.
- **A dialog opened over a playing video,** from the roadmap's list.
- **Sections other than chats** in a translucent window, such as a
  profile opened in one column: read, not run.
- **The list of topics and of saved chats,** which use the same list code,
  and moves the frozen list applies late, which stay instant by design.
- **A second display or another refresh rate.**
- **The look**, which is the user's to judge.
