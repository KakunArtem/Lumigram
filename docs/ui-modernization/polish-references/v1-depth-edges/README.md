# V1 Depth and edges: visual reference

Date: 2026-12-22. Status: [built](../../checks/polish-depth-edges.md) on
2026-12-23 from its [plan](../../plans/2026-12-23-polish-depth-edges.md). Index:
[visual polish references](../README.md).

Soft Panels separates every surface with one 1 px border and no shadow. V1
adds a 1 px top highlight where it can be seen, a soft two-layer shadow on the
few elements that float over messages, and names five elevation levels so
later work picks one. Fills, radii and sizes stay as built.

It also answers the one row left in the architecture's
[open decisions](../../architecture.md#open-decisions): the composer drop
shadow.

## Files

- [Reference sheet](depth-edges.html): standalone, needs the checkout for the
  font.
- [Screenshot](depth-edges.png) of the sheet, rendered at 100% by headless
  Chrome on Windows.
- [Shadow](choice-shadow.png) and [highlight](choice-highlight.png): panels B
  and A at 200%, the pictures the user chose from. The right column of each is
  what was chosen.
- [Fixes after the first look](fixes-first-look.png) ([source](fixes-first-look.html)):
  the chat list as a full container, and the day edge without the highlight or
  with a weaker one.

## Panels

| Panel | What it pins |
| --- | --- |
| A. Panel edge | The conversation panel's corner today and with the highlight, day and night, at 100% and 6x. Highlight `rgba(255,255,255,.80)` day and `.20` night, over the top of the border. |
| B. Floating elements | Composer, date pill and jump button with no shadow, the mockup's `0 3px 12px` at 8%, and two layers: `0 1px 2px` with `0 6px 16px`, 6% and 10% day, 30% and 32% night. |
| C. Popups | A menu and a notification card with a border and one shadow, and with the highlight and the popup elevation. |
| D. Elevation levels | E0 panel, E1 resting, E2 floating, E3 popup, E4 layer: which surfaces take which, with the shadow values for day and night. |

## Findings

- **The mockup's shadow does nothing at night.** 8% black over the night panel
  is not visible in panel B. A night value has to be several times heavier,
  which is why the proposal has separate day and night values.
- **The highlight does nothing on white.** The day composer, bars and popups
  are near-white fills, so a white top edge cannot show. In the day theme the
  highlight works on the translucent panels only; depth on raised surfaces
  comes from the shadow. At night it works everywhere.
- **The composer has no room above it.** `softPanelsComposeMargins` is 16, 0,
  16, 14. A shadow that spreads upward lands on the message list, which is
  another widget, and the 14 px below clips the lower spread at the panel
  edge. The plan has to say who paints the shadow.
- **The jump button already has a shadow.** `historyToDownBelow` draws a
  `history_down_shadow` layer in `historyToDownShadow`. E2 would replace that
  image, not add to it.
- **Popup shadows were not checked.** With menu transparency on, menus are
  native windows with the system backdrop. Which shadow they have today, and
  whether the app can still paint one, was not looked at.

## Chosen by the user

On 2026-12-23, from the two pictures above:

- The shadow: two layers, for the message field, the date and the jump button.
- The top highlight: yes.

Later the same day, after seeing it built: option A, no highlight by day, and
the chat list as a full container with its left side. In the evening the user
asked for the same at night, so the highlight is gone.

What the build changes from this sheet, popups above all, is listed in the
[plan](../../plans/2026-12-23-polish-depth-edges.md#differences-from-the-sheet).

## Notes

- "Today" columns are drawn from style values, not captured.
- Shadow values are CSS as drawn here. The native build paints shadows with
  its own code; the values are targets to match by eye in a real window.

![V1 depth and edges reference](depth-edges.png)
