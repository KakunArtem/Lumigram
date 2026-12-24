# V4 branded surfaces checks

Date: 2026-12-23. Built, checked and approved by the user. Plan:
[branded surfaces](../plans/2026-12-23-polish-branded-surfaces.md). References:
[start screen](../polish-references/v4-branded-surfaces/choice-start.png),
[no chat open](../polish-references/v4-branded-surfaces/choice-empty.png),
[About box](../polish-references/v4-branded-surfaces/choice-about.png),
[selection buttons](../polish-references/v8-buttons/selection-buttons.png).

Built on `49527eede8` with `lib_ui` `7b55b355`, which is unchanged.
Windows: 11 Pro, build 26300.
Interface scale: 100%, 125%, 150% and 200%.

## What changed

All of it only with the Soft Panels layout on. The user chose 1A, 2B and 3A.

- **Start screen:** the Lumigram icon in the card in place of the blue cover,
  soft color at the window's sides, a gradient button with dark text.

  ![Start screen](images/polish-branded-surfaces/start.png)

- **No chat open:** the icon's letter, in the label's color at 0.22, above the
  label.

  ![No chat open](images/polish-branded-surfaces/empty.png)

- **About box:** the icon, the name and the version as a pill, centered.

  ![About box](images/polish-branded-surfaces/about.png)

## The label with no chat open

On 2026-12-24 the user sent a screenshot of this screen from their desktop: it
"looks very off", and the text bubble needs to be adjusted. The white bubble
matched the reference, which was drawn, but was too strong on the real panel.

On the see-through panel the label now has the soft hover fill of the other
controls, regular text and more room (`softPanelsEmptyLabelPadding`). On a
wallpaper and with the layout off it is the old bubble. The letter is as it was.

![The label by day and at night](images/polish-branded-surfaces/empty-label.png)

Pass at 100% and 200%, day and night, with transparency, without it and with the
layout off: 6 runs, 0 failures. It now shares its fill with the
[date pills](messages.md#soft-date-pills-and-service-messages); the text has 7.70:1 by
day and 9.59:1 at night.
Captured in a hidden window; the user approved it on 2026-12-24.

## Selection buttons

The user asked for these with a screenshot of the header while messages are
selected: "we need to update those buttons as well, make it smaller". Forward,
Send now, Delete and Cancel are 28 px high instead of 34, with 12 px text and
no capitals, as V8's other buttons.

![Selection buttons](images/polish-branded-surfaces/selection.png)

## How it was checked

A disposable `-testagent` scenario opened the sign-in window and a main window
with a made-up account, hidden and offline. It measured the captures and went
from the start screen to the QR and phone steps and back with animations slowed
ten times. The captures show what the app paints, not the desktop; real glass
is behind them only in the user's own look.

The checks ran on the old code first and failed there with the layout on. The
checks for the button's fade and straight sides were added later; the fade
check failed twice before its fix, and the uneven sides were first seen in a
capture.

## Rows

| Row | Result |
| --- | --- |
| Runs | Pass: 16 of 16. With the layout on, 144 checks with transparency and 135 without; 63 with the layout off. |
| Start screen | Pass: card in the middle, icon in it, gradient ends and hover color, no line under the title bar; at 380 by 480, 800 by 600 and 1300 by 800; the same after two theme changes. |
| Steps | Pass: the icon fades on the way to the QR step and back, and the button fades in with its own color on the phone step and back on the start screen. |
| No chat open | Pass: the letter's shape above the label, both sizes, day and night; nothing left of it behind an open chat. On a wallpaper checked by eye. |
| About box | Pass: centered, the pill opens the changelog. At 380 by 480 the box fits. |
| Selection buttons | Pass: 28 px, in the middle, no overlap at 1000 and 380 px, straight sides. |
| Contrast | Pass: the gradient button's text is at least 4.95:1, hovered 5.83:1, in `test_window_material`. |
| Layout off | Pass: 17 still captures of the start and phone steps are identical at 100%. The others differ only where the app moves or loads by itself: loading rows, frames taken in mid-slide, the QR code's center and the wallpaper's gradient, which differs by up to 5 levels between two runs with this change too. The selection buttons keep 34 px. |
| Unit test | Pass: `test_window_material`, 227 checks. |
| Clean build | Pass: no errors, and no test code in the app. |

## Review

A fresh reader found two faults, both fixed:

- When the button is replaced within one step, as when a code moves to
  Fragment, a subscription still used the old button. It could have crashed,
  with the layout off too. Found and fixed by reading; no test here can receive
  such a code.
- The button faded in with the previous step's color and then jumped.

Found in the captures and fixed:

- The title's fade passed over the fading icon as a pale box. The icon now
  slides up ahead of it.
- Small notches in the sides of the selection buttons. The shared drawing of
  buttons with separate corners needs corners of at most a quarter of the
  height; with the layout on all four are equal, so they are drawn plainly.

## Not checked

The user said "looks good" after being asked to look, without naming single
screens, so these stay open:

- Sign-in past the phone step, which needs a real account.
- A version text with a commit, as canary builds have. The pill is limited to
  the row's width and shortens its text; this was read in the code.
- Selection buttons in other languages, and with "Send now".
- Three-column windows with no chat open.
