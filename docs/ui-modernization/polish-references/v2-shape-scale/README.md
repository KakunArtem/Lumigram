# V2 Shape scale: visual reference

Date: 2026-12-22. Status: minimal chosen by the user on 2026-12-23;
[built](../../checks/polish-shape-scale.md) that day from its
[plan](../../plans/2026-12-23-polish-shape-scale.md). Index:
[visual polish references](../README.md).

The Soft Panels plans set each element's corner radius on its own, so the
build has seven values. V2 lists them and shows two ways to make them a scale:
a minimal one that removes the single odd value, and a full one of four steps.
It also drafts the token list a `DESIGN.md` for the fork would hold.

## Files

- [Reference sheet](shape-scale.html): standalone, needs the checkout for the
  font.
- [Screenshot](shape-scale.png) of the sheet, rendered at 100% by headless
  Chrome on Windows.

## Panels

| Panel | What it pins |
| --- | --- |
| A. Radii today | The 19 Soft Panels radius values found in the style files, grouped by value: 4, 8, 9, 10, 12, 14 and 18. |
| B. Two proposals | Per element: today, minimal (9 becomes 10) and full (6 / 10 / 14 / 18). |
| C. The same pieces at 200% | Search field, selected row, conversation bar, menu and box with buttons, in the three states. |
| D. Token list | Radius steps, the nested-corner rule, border, panel frame, insets and row sizes as found, and a pointer to V1's elevation levels. |

## Findings

- **Only 9 is out of line.** Bars, the search field and the theme editor
  sample use 9 next to rows and pills at 10. The minimal proposal is three
  style values.
- **Menus are already consistent.** A 12 px menu with 4 px padding and 8 px
  item highlights has matching corners (12 − 4 = 8). The full proposal moves
  both by 2 and keeps the match.
- **Boxes at 8 were a recorded outcome.** The architecture's
  [progress table](../../architecture.md#progress) records for transient
  surfaces that boxes and inline results keep their radius. The full proposal changes boxes to
  14, so it reverses that and needs the user's word.
- **Buttons are the toolkit's.** `buttonRadius` is one `lib_ui` value used
  everywhere. Changing it only under Soft Panels needs a fork hook or parallel
  button styles. The [buttons reference](../v8-buttons/README.md), added
  later at the user's request, replaces this sheet's 6 px for buttons with
  10 px.
- **Spacing has no odd values worth changing.** Insets are 12, 14 and 16,
  frame gaps 4 and 6. Panel D records them and proposes nothing.

## User decisions

On 2026-12-23 the user chose minimal and to keep the token list as
[DESIGN.md](../../DESIGN.md).
The questions were:

- Leave as is, minimal, or full. The differences are 1 to 2 px except for
  boxes (8 to 14) and buttons (4 to 6).
- Whether to keep the token list as a `DESIGN.md` in this directory.

## Notes

- Panel A covers values that Soft Panels added or switches to. Radii that are
  the same with and without Soft Panels, such as reaction tags and link
  ripples, are not listed.
- Panel C draws the pieces at Telegram's 100% sizes, magnified twice. The row
  and bar texts are shortened to fit.

![V2 shape scale reference](shape-scale.png)
