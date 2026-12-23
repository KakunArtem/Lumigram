# V4 Branded surfaces: visual reference

Date: 2026-12-22. Status: [planned](../../plans/2026-12-23-polish-branded-surfaces.md)
on 2026-12-23 and [built](../../checks/polish-branded-surfaces.md) the same
day with the user's choices 1A, 2B and 3A. Index:
[visual polish references](../README.md).

The rename to Lumigram changed names and icons, not the screens that introduce
the app. V4 gives three of them the app's mark and its gradient: the sign-in
start step, the empty conversation area and the About box. Everyday chrome
stays on the theme's accent.

## Files

- [Reference sheet](branded-surfaces.html): standalone, needs the checkout for
  the font and for `Telegram/Resources/art/icon256.png`.
- [Capture](today-start.jpg) of the sign-in start step: the installed build
  (7.4.5 beta 11) started with an empty profile folder on 2026-12-22.
- [Screenshot](branded-surfaces.png) of the sheet, rendered at 100% by headless
  Chrome on Windows.

- Choices, 2026-12-23, at 200%: [start screen](choice-start.png),
  [no chat open](choice-empty.png) and [About box](choice-about.png), from
  [one page](choices.html). They use the app's sizes after V8 and replace the
  sheet where they differ. Today's start screen in them is captured from the
  app ([day](today-start-day.png), [night](today-start-night.png)); the rest is
  drawn.

## Panels

| Panel | What it pins |
| --- | --- |
| A. Sign-in start step | The capture, the proposal for day and night at 70%, and a list of what the proposal stops using, what stays and what is open. |
| B. Empty conversation area | The service pill alone, and with a 72 px glyph above it, day and night. |
| C. About box | Today's box drawn from its strings, and the proposal's centered head with the mark, the name and the version as a pill. |
| D. Gradient button and rules | The start button's contrast today and with the gradient, the mark and the glyph, and where none of this may appear. |

## Findings

- **The start step still shows Telegram's plane.** The capture shows the blue
  cover with the plane and cloud icons above the Soft Panels card.
  `introCoverIcon` in `intro.style` is built from four `intro_plane_*` icons.
  Only the start step has a cover.
- **The start button fails contrast today.** White on `activeButtonBg`
  `#40a7e3` is 2.67:1. This is upstream's default day palette, not something
  Soft Panels introduced, and it applies to every primary button.
- **The gradient needs dark text.** The icon's gradient runs from `#3EE6D6` to
  `#A96AF0` (stops read from `icon.svg`). White text would fail on the light
  end. Ink `#0f1c26` gives 11.11:1 on the lightest stop and 4.95:1 on the
  darkest.
- **The About box closes with "Close".** `about_box.cpp` adds a single
  `lng_close` button; the title is the app name and the version is a link.
  Panel C keeps all three.

## Needs from the user

- Scope: the start step is shared with other platforms and with Soft Panels
  off. Replace the cover everywhere or only under Soft Panels.
- The mark: Settings offer 20 app icons. The sheet uses the default one.
  Following the chosen icon is possible and not drawn.
- Whether the gradient button is wanted, or the start button should stay the
  theme's primary button.

## Notes

- The capture was taken in the background, which shows the window material as
  flat grey. In a focused window it is the frosted material.
- Today's About box and empty conversation area are drawn, not captured.
- The glyph in panel B is a drawn "L" with round ends, close to the icon's
  letter but not traced from it.

![V4 branded surfaces reference](branded-surfaces.png)
