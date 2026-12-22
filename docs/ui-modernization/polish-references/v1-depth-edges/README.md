# V1 Depth and edges: visual reference

Date: 2026-12-22. Status: proposal, no plan. Index:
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

## Needs from the user

- The composer shadow: none, the mockup's, or two layers.
- Whether the top highlight is wanted at all. It is the more visible half at
  night and nearly invisible by day.

## Notes

- "Today" columns are drawn from style values, not captured.
- Shadow values are CSS as drawn here. The native build paints shadows with
  its own code; the values are targets to match by eye in a real window.

![V1 depth and edges reference](depth-edges.png)
