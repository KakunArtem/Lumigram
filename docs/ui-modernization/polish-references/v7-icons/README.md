# V7 Icons: visual reference

Date: 2026-12-22. Status: built on 2026-12-23 with 2 px lines (1A) and
a filled open folder (2A). [Plan](../../plans/2026-12-23-polish-rail-icons.md),
[checks](../../checks/polish-rail-icons.md). Index:
[visual polish references](../README.md).

The foundations plan kept Telegram's icon shapes and raised only their colors.
The approved mockup draws thin outline icons. V7 puts the real icon files next
to an outline set for the icons that are always on screen, and counts what a
replacement would involve.

## Files

- [Reference sheet](icons.html): standalone, needs the checkout: it loads the
  icon files from `Telegram/Resources/icons` and `Telegram/lib_ui/icons`.
- [Screenshot](icons.png) of the sheet, rendered at 100% by headless Chrome on
  Windows.

- Choices, 2026-12-23: [line weight](choice-weight.png), [the open
  folder](choice-selected.png) and [the whole set](icon-set.png), from
  [this page](choices.html). The icons here are the real drawings, the filled
  ones are the app's files, and sizes and colors are measured in the build.
  The megaphone's sound wave was shortened after the review.

## Panels

| Panel | What it pins |
| --- | --- |
| A. One by one | 24 icons: the shipped file at its 100% size beside a 22 px outline drawing with a 1.7 px stroke. |
| B. In place | Rail, conversation header, composer and a menu with each set, day and night. |
| C. Stroke weight and scale | The bitmaps and outlines of 1.5, 1.7 and 2 px at 100%, 125% and 150%. |
| D. Size of the job | Three tiers with icon counts, and the whole set. |

## Findings

- **Most of Telegram's icons are already outlines.** Side by side, the header,
  composer and menu icons differ from the outline set in detail, not in kind.
  Replacing them would change little that a user notices.
- **The rail is the real difference.** The folder icons (`folders/`) and the
  send icon are filled shapes, heavier than everything around them. In panel B
  the rail is where the two sets look unlike each other.
- **The emoji button is half code.** `chat/input_smile_face` holds only the
  face; the circle is painted by the button (`lineFg` in `historyAttachEmoji`).
  The same circle turns into the button's loading animation, so a replacement
  icon has to keep that split.
- **The set is large and moves.** 1,153 icon files without the 2x and 3x
  copies: 820 PNG and 333 SVG. 306 are in `menu/`, 81 in `folders/`. Upstream
  adds and redraws icons in most releases.
- **SVG is already in use.** A third of the files are SVG, so an outline set
  can ship as SVG without new tooling.

## Needs from the user

- Suggested: outline versions of the folder icons only, which makes the rail
  match the rest, and nothing else. The plan counted 31 of them; the other
  files here are unused or lines already.
- Or leave the icons alone. Replacing the whole set is not suggested.

## Notes

- The outline drawings were made for this sheet in the readable mockup's
  style. They are stand-ins to judge the direction, not final artwork.
- Icon colors are the mockup's secondary text color for both sets. The build
  uses the raised icon entries from the foundations plan.
- The bitmaps are shown through a CSS mask from the 3x files, so their edges
  are cleaner here than the 1x files are at 100% scale on a real display.

![V7 icons reference](icons.png)
