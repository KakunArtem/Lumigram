# V3 motion checks

Date: 2026-12-23. Done: built, checked and approved by the user the same day. Plan:
[motion](../plans/2026-12-23-polish-motion.md). Reference:
[V3 record](../polish-references/v3-motion/README.md), with a page
[to try](../polish-references/v3-motion/motion-live.html).

Built on `b6f8dc6ca5` with `lib_ui` `2a3dc83b`, plus this change in both.
Windows: 11 Pro, build 26300.
Interface scale: 100%, 125%, 150% and 200%.

## What changed

With the Soft Panels layout on:

- The highlight of the open chat glides to the next one in 180 ms, and so do
  the highlight and marker of the selected folder. The chat still opens at
  once. When the old or the new row is out of view, the highlight switches at
  once.
- Bars and sections that slide open or closed take the same 150 ms as before,
  but start fast and settle.

Menus are unchanged. With "Interface animations" off nothing moves.

![The glide by day](images/polish-motion/glide-day.png)

![The glide at night](images/polish-motion/glide-night.png)

## How it was checked

A disposable `-testagent` scenario opened the real main window, hidden and
offline, with 14 made-up chats and three folders. It slowed animations ten
times, found the highlight in the painted list and compared its place with the
curve. The captures show what the app paints, not the desktop.

The same checks ran on the old code first: 9 of them failed there with the
layout on, all because the highlight was already at its end or the bar opened
evenly.

## Rows

| Row | Result |
| --- | --- |
| Runs | Pass: 20 of 20, 42 checks each with the layout on and 4 with it off. The layout-on runs at 125%, 150%, 200% and with transparency off were made before a last correction of the test's own setup, which changes nothing with the layout on. |
| Glide | Pass: one row, eight rows, up and down, chats and folders, folders with and without icons. One even color across row borders. |
| Second click during a glide | Pass. It turns from where it is. |
| Changes during a glide | Pass: a message moves the row, the row is removed, the list scrolls, the folder changes, the folder column changes its style. |
| Slow chat | Pass. A 600 ms block in the click or right after it does not shorten the glide. |
| Out of view, animations off | Pass. In place at once. |
| Bar | Pass: on its curve, turns back without a jump, ends closed and hidden, and is evenly paced with the layout off. |
| Cost | Pass. Painting the whole list in this Debug build takes 5 to 8 ms, gliding or not. |
| Solid parity | Pass. With the layout off, 30 captures before and after differ only in the 4 px strip of the fading scroll bar and, in one theme, in the chat's wallpaper. Both also differ between two runs of the new code. |
| Unit test | Pass: `test_window_material`, 217 checks. |
| RTL | Not applicable: the app never switches the layout to right-to-left ([final record](final.md#matrix)). |

## Review

A fresh reader found one fault and one risk. Both were reproduced by a failing
check and fixed:

- A glide that was cancelled, as when the next topic is out of view, left a
  piece of the highlight on the rows it was crossing.
- A chat that is slow to paint used up most of the glide before its first
  frame: 97% after a 600 ms block at a tenth of the speed. A late frame now
  moves the glide on by at most 20 ms.

Left as it is: the clicked row loses its hover color at once, just before the
highlight arrives, as in the reference page.

## Not checked

The user said "looks good" after being asked to try it, without naming single
states, so these stay open:

- Real chats that are slow to open, and lists of topics.
- Sections in settings and profiles where an arrow turns beside the sliding
  part. The arrow turns evenly while the section settles; this was read in the
  code, not captured.
- Dragging a folder or a pinned chat during a glide. The code stops the glide
  for a pinned chat and follows the button for a folder.
