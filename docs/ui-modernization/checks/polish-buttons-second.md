# Buttons, second round, checks

Date: 2026-12-24. Built during the night on the user's word to
continue without questions; the user has not judged the look yet. Plan:
[buttons, second round](../plans/2026-12-24-polish-buttons-second.md).
Reference: [V8 sheet](../polish-references/v8-buttons/README.md), option 2.

Commit: `d72fa1fc59`, with `lib_ui` `ea9ac69e`. Windows: 11 Pro, build 26300.

## What changed

- A wide button at the bottom of a box is 36 px high, from 38 to 44 px. The
  rule is in `BoxLayerWidget`, so no box style was edited.
- An old corner of 6 or 8 px is raised to the 10 px of every other button.
  Smaller badge corners and full pills keep theirs.
- Topics, comments, pinned messages, the admin log and search in a chat have the
  floating strip and the capsule of the main chat instead of a square bar.

![Strips by day](images/polish-buttons-second/strips-day.png)

![Strips at night](images/polish-buttons-second/strips-night.png)

![Boxes by day](images/polish-buttons-second/boxes-day.png)

![Boxes at night](images/polish-buttons-second/boxes-night.png)

## How it was checked

A disposable `-testagent` scenario opens the real screens with a made-up,
offline session in a hidden window. These are pictures of what the app paints,
not of the desktop.

## Rows

| Row | Result |
| --- | --- |
| Boxes and strips | Pass at 100%, 125%, 150% and 200%, day and night: 53 checks in each run with transparency, 47 without it. |
| Layout off | Pass: 47 checks in each run; button heights are the old ones and no strip has a margin. Looked at, not compared with pictures from before. |
| Section slide | One moment of a slide to the pinned messages: the strip stays in place while the label moves. |
| Unit tests | `test_window_material`: 578 checks, 0 failures. |

## Review

Two independent reviews. Fixed after them:

- "Your color" cut the bottom off its button, which holds two more buttons.
- Labels sat 3 px low in the sticker set box and in the folder link box.
- The gift and message icons moved off the strip.
- The strip was missing during a slide, also when the wallpaper is kept.
- The composer showed through the search bar in direct messages of a channel.
- The box about a denied login set its own height.

## Not checked

- The sticker set box with its price, which needs an account. It uses the same
  label rule as the folder link box, which was captured.
- The list of results in search in a chat, and search in direct messages of a
  channel. Both were read in the code.
- The other tall buttons listed in the
  [V8 record](polish-buttons.md#buttons-40-px-high-or-more) that are not in a
  box keep their height.
