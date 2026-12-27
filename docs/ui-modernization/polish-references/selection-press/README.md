# Selected chat on fast clicks: moving reference

Date: 2026-12-27. Status: the user chose B, "Glide starts on press", the
same day; it is [built](../../checks/animation-small.md#glide-on-press-2026-12-27)
and its feel waits for the user. Index:
[visual polish references](../README.md).

After trying the optimised build of the
[fast clicking change](../../checks/animation-small.md#fast-clicking-2026-12-26)
the user said the highlight still lags, that more speed would not help, and
that it might be better "the same color", and asked for a mockup.

## Files

- [Try it](selection-press.html): four small chat lists that answer real
  clicks, and a button that runs the same five fast clicks in all four at
  once, at real speed or five times slower. Standalone; it needs the checkout
  for the font. The chats are made up.
- [Still picture](selection-press.jpg), taken five times slower, 60 ms into
  the second press: the first three lists have just opened "North Coffee" and
  the button is down on "Book night".

![The four lists during the second press](selection-press.jpg)

## Why speed does not help

A chat opens when the mouse button comes up, about 100 ms after it goes
down. Today the highlight stays on the old chat for all of that time and the
pressed chat shows a grey ripple; only then does the highlight start to
travel. However fast it travels, grey comes first and blue second.

## The four lists

| List | What happens on a press |
| --- | --- |
| Today | Grey ripple while the button is down. On release the highlight glides, 180 ms after a pause and 90 ms when clicking fast. |
| A. Same color, on press | The pressed chat fills with the selection color from the click point in 120 ms. On release the old chat fades in 120 ms. Nothing travels. |
| B. Glide starts on press | No ripple. The highlight starts to glide to the pressed chat when the button goes down, 120 ms, so it has arrived when the chat opens. Moving the mouse away before release sends it back. |
| C. One neutral color | As A, with one grey for hover, press and selected, each stronger than the last, and no accent in the list. |

## Notes

- The mockup's times are its own. In A and C the press ripple and the
  selected fill are the same color, so the pressed row looks selected from the
  first frame.
- In B the highlight is on a chat that is not open yet for the time the
  button is held, and returns if the press is cancelled. In A and C the old
  chat keeps its fill until release for the same reason.
- A would change the list's ripple color and how the old chat's fill leaves;
  the glide between chats would go, in the folder list too if it should
  match. B keeps the glide and moves its start.
- C drops the [light tint](../../checks/chat-list.md#light-tint-2026-12-23)
  the user chose on 2026-12-23.

## The user's choice

- 2026-12-27: "B. Glide starts on press". Built in the chat list only; the
  folder list and the small tabs keep their glide on release. What the
  build does and where it differs from the mockup is in the
  [check record](../../checks/animation-small.md#glide-on-press-2026-12-27).
