# Smooth wheel scrolling prototype results (P3)

Date: 2026-12-24. Prototype P3 of the [animation plan](../animation-plan.md),
built by the [wheel scrolling plan](../plans/2026-12-24-animation-wheel-scroll.md).
Build: Debug, `lib_ui` `b393186b` with the review's fixes after it (`21d7a791`) and
tdesktop `5d094e20df`. Windows: 11 Pro, build 26300. Display: 2560 by 1440 at 120 Hz. Interface scale: 100%.
Window: 1280 by 800 with transparency on.

## Decision

**No-go, by the roadmap's rule for this prototype: if unclear, no. The
option stays off.** The glide itself does what was designed, and it never
ends anywhere but where the same notches would have put the content. Two
measured things speak against it:

- **A chat cannot repaint on every frame of the glide in this build.** A
  repaint of the chat takes 11 ms or more and a frame at 120 Hz is 8.3 ms,
  so the glide shows 60 to 84 frames a second, and while notches keep
  arriving the app paints for about nine tenths of the time against four
  tenths today.
- **The first movement comes later and is smaller.** Today the whole notch
  is drawn in a frame that starts under 1 ms after the wheel. With the
  glide the first frame starts 9 to 27 ms after it and carries 15% of the
  notch; half of the notch is there after about 45 ms.

Both figures are from a Debug build. An optimised build paints faster and
may fit the frame; that measurement waits for the Release dependencies,
which are not built on this machine. Whether the glide feels better is for
the user to try:

1. Settings, Advanced, Experimental settings: turn on "Smooth mouse wheel
   scrolling".
2. "Advanced animations" on.
3. Scroll a chat and the chat list with a mouse wheel.

## What the prototype does

- A notch of a mouse wheel on a list that scrolls up and down no longer
  moves the content at once. It adds its distance to the target of a
  spring, 40 radians a second and critically damped, and the spring's
  steps move the content. Quick notches add up and keep their speed.
- A wheel event that is not a whole notch moves the content at once, as
  today, and stops a glide where it is. That is how a touchpad arrives on
  Windows.
- Touch scrolling, the scroll bar, keys and lists that scroll sideways are
  untouched.
- If something else moves the content during a glide, such as a jump to a
  message, the rest of the glide goes on from the new place.

## Matrix

Checked by a disposable `-testagent` scenario in the real window on the
desktop: a plain scroll area for how the glide behaves, and a made-up chat
of four hundred messages for what it costs. With "Advanced animations" on
43 checks pass, with it off 30. A notch is 60 px at this scale. The cost
was read in two runs, before and after the review's fixes.

### How it behaves

| Question | How | Result |
| --- | --- | --- |
| Does one notch follow the spring? | The content's place at six frames against the spring's own figures | Yes, to the pixel: 8 px at 16 ms, 23 at 33, 34 at 48, 44 at 65, 50 at 81, 55 at 100, and 60 at rest |
| Does anything move before the first frame? | The place right after the notch | No |
| Do quick notches add up? | Three notches 16 ms apart | Yes: 8, 32, 68 and 103 px at the frames, 180 px at rest, and each frame covers more than the one before |
| A notch into the bottom edge | Half a notch above the bottom | Ends at the bottom |
| A notch back from the bottom | Right after | Starts at once, 34 px by the third frame, and ends one notch above the bottom |
| A jump from outside during a glide | A jump to another place with 38 px of the notch left | Ends 38 px past the place jumped to |
| A small wheel angle during a glide | A quarter of a notch, 23 px into a glide | The rest of the notch and the 15 px are there at once: 75 px in all, as without the option. Before the review's fix the rest of the notch was lost |
| A sideways wheel during a glide | A notch of a tilt wheel | The glide goes on and ends one notch down |
| An animation from outside during a glide | The content placed anew on six frames in a row | It stays where it was last placed. Before the review's fix it glided on by the 51 px that were left |
| The list destroyed during a glide | Deleted right after a notch | Nothing happens |
| Where a chat ends after 155 notches | Five rounds of a single notch and of thirty, both ways | The same place with the option on and off, in all four passes |
| With the option off, and with it on and Advanced off | The same notches | Every notch moves at once |

### What it costs

One chat, scrolled from its middle. Each figure is the median of four
rounds. A chat repaint here covers 55% of the window.

| Measure | Option off | Option on |
| --- | --- | --- |
| One notch: the first frame starts after | 0.8 ms | 8.8 ms in a quiet pass, 15 to 27 ms in the others |
| One notch: how much of it the first frame shows | All 60 px | 9 px |
| One notch: chat repaints | 1 | 13 |
| One notch: time spent painting | 78 ms | 167 ms |
| Thirty notches, one every 33 ms: chat repaints | 30 | 71 to 96 |
| Thirty notches: time spent painting | 385 to 390 ms of about 975 ms | 1040 to 1050 ms of 1130 ms |
| Thirty notches: one chat repaint | 10.8 ms | 11.0 to 14.6 ms |
| Thirty notches: from one frame to the next | 33 ms, the notches' own pace | 11.9 to 16.2 ms, where the display's is 8.3 ms |

With "Advanced animations" off the option's column equals the other one:
30 repaints and 389 to 396 ms.

In the second pass of each run the whole machine was slower, with and
without the option: 27 repaints in 336 to 343 ms without it, 80 or 81 in
878 to 906 ms with it. The proportion is the same.

## Review

One fresh reader read the change against the scroll area's wheel, touch
and overscroll code, the spring and the animation manager. With the option
off it found nothing that changes beyond a lookup in an empty table, and no
reachable crash. It found two points above minor; each was seen to fail in
a check before it was fixed:

- **A direct wheel event froze a glide and lost what was left of it.** A
  touchpad's stream that happens to hold one whole notch starts a glide,
  and the next event cut it after a few pixels. A direct event now lands
  the glide first, and an event that moves nothing, such as a sideways
  wheel, leaves it alone.
- **A glide waited out an animation from outside and then played on.**
  Notches during a jump to a message made the chat glide away from the
  message after the jump landed. A glide that is moved from outside on two
  frames in a row now stops.

Minor points taken:

- The request for more content at the bottom is made from where the glide
  is going, not from where it is, so it is not one notch late.
- The glide calls the scroll area through a copy it keeps on the stack, as
  the code around it does.

Left as limits, below: a single jump from outside, a scroll area that is
disabled during a glide, the table at exit and the test for a touchpad.

## Limits of the prototype

- **A Debug build.** The repaint that does not fit the frame is the
  figure most likely to change in an optimised build.
- **A wheel is told from a touchpad by whole notches.** A touchpad that
  happens to send a whole notch starts a glide that its next event lands,
  and a free-spinning wheel that sends fractions does not glide. The test
  for a touchpad device probably does nothing on Windows, where a
  touchpad arrives as the mouse. No such device was at hand.
- **A single jump from outside keeps the rest of the glide.** That is
  right when history is added above and wrong for Home, End or a jump to
  a message, which end the rest of a notch past their place. The scroll
  area cannot tell the two apart.
- **A scroll area disabled during a glide** keeps trying for up to a
  second, and scrolls what is left if it is enabled again in that time.
- **When a frame takes over 20 ms the glide slows down** with it, since
  the spring never steps further than that at once.
- **The glides live in a table beside the scroll areas.** A scroll area
  that outlived the app would be cleared too late at exit. None was found.
- **A glide in one list does not know about another.** Each list has its
  own.
- **The chat list, a chat with media, other scales, a second display**:
  not run.
- **Qt's own kinetic scroller**, a separate experimental option, was left
  off and not tried together with this one.

## If it becomes a go

- Measure in an optimised build first.
- Give the first notch a starting speed, so its first frame shows more
  than 15%.
- Keep the glide in the scroll area itself in place of the table beside
  it.
