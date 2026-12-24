# V5 Ambient color: visual reference

Date: 2026-12-22. Status: built on 2026-12-24 without the grain ([checks](../../checks/polish-ambient-color.md)). Index:
[visual polish references](../README.md).

The built panels are one neutral tint over the window material. V5 looks at
giving them a faint color, and at a slowly moving background for the lock and
sign-in screens. It is the proposal with the most readability risk, so the
sheet computes the contrast each variant leaves.

## Files

- [Reference sheet](ambient-color.html): standalone, needs the checkout for the
  font. "Play" runs the lock screen background.
- [Screenshot](ambient-color.png) of the sheet, rendered at 100% by headless
  Chrome on Windows. The lock screen is the still frame.

## Panels

| Panel | What it pins |
| --- | --- |
| A. Glows in the panels | Neutral panels, the mockup's two glows at 30%, and the open chat's color matched to the panel's brightness at 34%, day and night, each with the worst contrast of secondary text. |
| B. Lock and sign-in | Two blurred shapes in the icon's colors behind the material, drifting over about 30 seconds, day and night. |
| C. Grain | Flat fill, light grain and strong grain for the solid fallback. |
| D. Rules | Seven rules: hue not brightness, floors, panels only, color source, static in the main window, motion only on lock and sign-in, an off switch. |

## Findings

- **The mockup's glows were never built.** The readable mockup paints two
  radial glows behind the panels. A search for "glow" in `window_material*.cpp`
  and `ui_material*.cpp` finds nothing.
- **There is little contrast to spend.** In the sheet's model secondary text
  is 4.68:1 by day and 5.11:1 at night before any glow, against a 4.5:1
  target.
- **A plain chat color fails.** A purple chat color painted as it is, at only
  16%, drops secondary text to 3.86:1 by day and 3.89:1 at night.
- **Brightness-matched color passes.** Shifting the color to the panel's
  brightness first leaves 5.16:1 and 5.82:1 at 34%. The mockup's own glows
  pass narrowly: 4.67:1 and 4.91:1.
- **Matched color is pale by day.** A color as bright as the day panel is
  close to white, so the day variant is hard to see in panel A. The effect is
  mostly a night one.

## Needs from the user

- Whether to pursue this at all. It is the least certain proposal and adds a
  setting.
- If yes: panels, the lock background, or both. Grain is optional and weak.

## Notes

- The contrast figures use the mockup's fills (0.79 and 0.81) and text tokens
  over a black and a white desktop. The build's fills and its adjusted text
  entries differ, so a plan must recompute them with the material fill code
  before promising a number.
- The source of the color in rule four, the chat's color and the theme
  accent, is a suggestion that nothing in the code enforces yet.

![V5 ambient color reference](ambient-color.png)
