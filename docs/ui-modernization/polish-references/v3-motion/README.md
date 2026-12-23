# V3 Motion: visual reference

Date: 2026-12-22. Status: [planned](../../plans/2026-12-23-polish-motion.md);
the user chose the glide at 180 ms and the bars, not the menu fade.
[Built and approved](../../checks/polish-motion.md) on 2026-12-23. Index:
[visual polish references](../README.md).

The foundations plan checked that Soft Panels adds no motion, and it does not:
every duration and easing is upstream's. V3 proposes one new movement, a curve
for two existing ones, and a written timing set. Everything stays behind the
"Interface animations" setting.

## Files

- [Reference sheet](motion.html): standalone, needs the checkout for the font.
  The "Play the live cells" button runs each animation in the page.
- [Screenshot](motion.png) of the sheet, rendered at 100% by headless Chrome on
  Windows. It shows the frames; the live cells are at rest.

- [Try it](motion-live.html), 2026-12-23: two small working windows side by
  side, today and new, with a choice of speed and a slow view. It uses the light
  tint and the app's row sizes. Its curve is the app's own `easeOutCubic`, as in
  the plan. [Still picture](motion-live.png), one third into each movement.

## Panels

| Panel | What it pins |
| --- | --- |
| A. Selection glide | The selected fill moving between chat rows in 180 ms, with frames at 0, 60, 120 and 180 ms, against today's one-frame switch. The rail's pill and marker would move the same way. |
| B. Menu opening | Today's instant transparent menu, upstream's 150 ms reveal, and the proposal: the window appears at once and the items fade in and rise 6 px over 120 ms. |
| C. Bars and strips | The pinned bar opening in 150 ms, linear as today and on the move curve. |
| D. Timing set | The two curves, six named durations with what uses them, and four rules. |

## Findings

- **The selection is not animated today.** A search of
  `dialogs_inner_widget.cpp` and `dialogs_layout.cpp` finds no animation of the
  active row; the fill switches when the chat does.
- **Slides are linear.** `SlideWrap` in `lib_ui` animates with `anim::linear`
  over `slideWrapDuration`, 150 ms. Panel C keeps the duration and changes the
  curve, which is a toolkit change behind a hook.
- **The send button already animates.** `SendButton` changes state over
  `universalDuration`, 120 ms. V3 leaves it alone.
- **Menus became instant with transparency.** The final record lists instant
  Acrylic menus as a changed behavior. Panel B's item fade is unproven: it
  assumes content can animate inside a native-backdrop popup without
  flicker. It needs a prototype before a plan.
- **Percentages are computed.** The captions' progress values come from
  `cubic-bezier(.2, 0, 0, 1)` evaluated in the sheet: 73% at one third of the
  duration, 95% at two thirds.

- **Correction, 2026-12-23: the reply strip does not slide.** Panel C names it,
  but it appears at once today. The bars above the messages do slide.

## Needs from the user

- Which of the three to build. The glide is the most visible; the slide curve
  is the cheapest; the menu fade is the least certain.

## Notes

- Chat rows in panel A are drawn shorter than Telegram's 62 px to fit seven
  lists in a row, so the real glide covers more distance in the same time.
- Nothing here loops or runs without a user action.

![V3 motion reference](motion.png)
