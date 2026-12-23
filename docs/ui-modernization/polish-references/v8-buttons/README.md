# V8 Buttons: visual reference

Date: 2026-12-22. Status: built by the
[plan](../../plans/2026-12-22-polish-buttons.md) and approved by the user on
2026-12-23. Index:
[visual polish references](../README.md).

The user asked on 2026-12-22 for the buttons to be redesigned: "a bit softer,
maybe smaller", and not "big and empty". The sheet reads that as three
changes: rounder corners, tinted fills in place of solid bars and bare labels,
and buttons that are lower and only as wide as their label needs. That reading
is this sheet's, not the user's wording.

## Files

- [Reference sheet](buttons.html): standalone, needs the checkout for the font.
- [Screenshot](buttons.png) of the sheet, rendered at 100% by headless Chrome
  on Windows.
- [Selection buttons](selection-buttons.png), from
  [this page](selection-buttons.html): Forward, Delete and Cancel while
  messages are selected, before and after. The user asked for them to be
  smaller on 2026-12-23. [Built](../../checks/polish-branded-surfaces.md#selection-buttons)
  with V4.

## Panels

| Panel | What it pins |
| --- | --- |
| A. In place | Sign-in, lock, a confirming box, a box with one wide action and the conversation's bottom action: today, option 1 (softer, same sizes) and option 2 (softer and smaller). |
| B. Option 2 at night | Four of the same places with the night theme's button colors. |
| C. How round | A filled and a tinted button at 200% with 4, 6, 8 and 10 px corners and as a pill. |
| D. States and contrast | Filled, tinted, label and tinted red in rest, hover, pressed, keyboard focus and disabled, day and night, with the label contrast of each kind. |
| E. Sizes | Each value today and in option 2, and the style or code that holds it. |

## Findings

- **Buttons were never part of the redesign.** There are 120 `RoundButton`
  styles; 58 derive straight from `defaultActiveButton`, 16 from the light
  button and 8 from the box button. The default is 34 px high with 4 px
  corners and the label's width plus 34 px.
- **The large ones are set one by one.** 28 styles set a height of 40 to
  52 px. Sign-in is 300 × 42 and the lock screen 225 × 42, both fixed in the
  style. Elsewhere the width comes from code: 47 calls to `setFullWidth`.
- **The single wide action was drawn from the wrong place.** Panel A's
  fourth row took its 44 px from `backgroundConfirm`, which is three stacked
  buttons in the wallpaper's "apply for both" overlay, and its label from the
  wallpaper box, whose buttons are ordinary box buttons. The real pattern is
  13 box styles with `buttonWide`, each with its own 42 px button style.
  Found on 2026-12-22 while writing the plan, which leaves these for later.
- **Every box style holds its own copy of the button style.** A box's
  default button is a field of the box style, not a shared object, so a
  different height for box buttons means changing each box style.
- **The conversation action has no shape at all.** `softPanelsComposeButton`
  sets the fill and the hovered fill to transparent, so "Join Channel" is a
  bare label in a 46 px strip, hovered or not.
- **`buttonRadius` is also used as a text inset.** The sign-in steps place
  their title, description and links at `contentLeft() + st::buttonRadius`.
  Raising that one value would shift those texts by 6 px, so a rounder button
  needs its own value under Soft Panels.
- **A tint costs contrast.** In the default day theme the label color on the
  box is 3.78:1 already, and on its own hovered tint 2.90:1. The proposal
  moves a tinted button's label toward the text color until it reaches 4.5:1:
  25% by day (`#11689a`, 4.67:1) and 35% at night (`#9ecdf7`, 4.62:1); for
  the red, 20% and 45%.
- **The filled button's contrast is the theme's.** White on the default day
  button color is 2.67:1, today and in both options. V8 changes shape and
  size, not that color; [V4](../v4-branded-surfaces/README.md) records the
  same number.
- **One pill exists already.** The theme editor's Save button,
  `themeEditorSoftSave`, is 40 px with a 20 px radius.

## User decision

On 2026-12-22 the user chose option 2 with 10 px corners: softer and smaller,
as drawn in the right column of panel A and in panel B. The pill and option 1
are not taken.

The same day the user approved the plan and with it the reach: the corner on
every button that sets none of its own, the new sizes in sign-in, lock and the
conversation action, and the tint on a box's confirming button. Box buttons keep
their 34 px. Wide box buttons and the other tall buttons follow screen by
screen.

## Outcome

Built on 2026-12-22. The [check record](../../checks/polish-buttons.md) has the
captures, the measured contrast and the list of buttons left for later.

- Every tinted label reaches 4.5:1; the lowest is 4.51:1.
- The labels came out as `#00689f` by day and `#73bcfc` at night with window
  transparency off, and `#005583` and `#a0d1ff` with it on. With it on, the day
  tint is greyer than drawn here.
- The toolkit draws nothing on a button with keyboard focus, so the outline in
  panel D exists only in this sheet.

## Notes

- This sheet replaces the button row of the
  [shape scale](../v2-shape-scale/README.md)'s full proposal, which put
  buttons at 6 px.
- Button colors are the default day palette's and the bundled night theme's,
  on the mockup's surfaces. A cloud theme brings its own.
- The places in panel A are drawn, not captured. The sign-in card's
  proportions follow the capture in V4. "Delete chat" is a stand-in title.
- The pressed and focus states are drawn as a darker fill and a 2 px outline.
  Both are stand-ins: the toolkit shows a press as a ripple, and draws nothing
  for keyboard focus.
- Shrinking a button shrinks its click area, except the conversation action,
  where the whole strip keeps taking the click.

![V8 buttons reference](buttons.png)
