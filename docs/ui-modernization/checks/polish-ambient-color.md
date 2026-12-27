# V5 ambient color checks

Date: 2026-12-24. Built during the night on the user's word to "implement all
parts"; the user approved the look the same day. Plan:
[ambient color](../plans/2026-12-24-polish-ambient-color.md). Reference:
[V5 record](../polish-references/v5-ambient-color/README.md).

Built on `d3b2f16cad`; `lib_ui` did not change.
Windows: 11 Pro, build 26300.
Interface scale: 100%, 125%, 150% and 200%.

## What changed

With the Soft Panels layout and transparency on, the conversation panel takes a
faint tint of the open chat's color and the chat list a tint of the accent.

![Panels before and after, day and night](images/polish-ambient-color/panels.png)

The lock and start screens have V4's glow, which now drifts once, for 30
seconds, each time the window becomes active, and then stands still.

![The lock screen at rest and in the middle of a pass](images/polish-ambient-color/lock.png)

"Soft color in panels and lock screen", in Settings > Chat Settings, turns all
of it off. It is on at first.

Two older faults went with it. The loading rows covered the see-through chat
list with a solid block, and the picture in a shared folder's box had a dark
column by day, which V7 had found.

![The loading rows and the folder box before and after](images/polish-ambient-color/fixes.png)

## Figures

- **Text:** at least 4.51:1 on the list and on each of the seven chat colors,
  day and night, over the darkest and the brightest desktop. Icons 3.01:1.
- **Transparency:** unchanged, except at night above about 65%, where the panel
  is up to 3 points less transparent so that text stays readable.
- **Cost:** opening a chat replaces one color. The panel colors take 5 to 15 ms
  to compute in a Debug build, and up to 136 ms at night at full transparency.
  They are computed on a theme or setting change only.
- **Glow:** ten frames a second; one full-window frame takes about 10 ms at
  100% and 28 ms at 200% in a Debug build.

## How it was checked

A disposable `-testagent` scenario opened the real main window, hidden, with a
made-up session, and opened chats of each color. It measured every text entry
on every tint, compared the palette before and after, and counted the signal
that ends slides. The lock and start screens were run through a whole pass.
Unit tests cover the tint and the glow in four themes.

The captures show what the app paints, not the desktop, and the chats are made
up.

## Rows

| Row | Result |
| --- | --- |
| Tint | Pass. Each chat color gives its own tint, and no chat gives the accent. |
| Text | Pass, see the figures. |
| Transparency setting | Pass at 0, 50, 60, 70, 80 and 100%. |
| Opening a chat | Pass. No palette entry changes and no slide ends. |
| Setting off | Pass. Identical to before, apart from the loading rows. |
| Runs | With the layout on, 163 checks pass at every scale, day and night, 30 without transparency. With it off, 88 pass at 100% and 150%; 3 more failed only because the old look paints the selected row across the sampled margin. |
| Layout off | Pass. Identical to before, apart from the loading rows. |
| Transparency off | Pass. No tint; the glow works. |
| Glow stops | Pass. After its pass, when the window is not active, when hidden, and with "Interface animations" off. |
| Title bar | Pass. The glow fades out before it, so there is no line. |
| Loading rows | Pass. The list keeps its background while they fade away. |

## Chat color off by default, 2026-12-27

After using the released build the user said the chat's own color "looks
off" and asked to turn it off by default and put a switch in the settings.

The conversation panel now takes the accent, like the chat list, whichever
chat is open. "Tint each chat with its own color", a new checkbox under
"Soft color in panels and lock screen", brings the chat's color back. It is
off at first, also for people who had the old look, and it is hidden while
the soft color is off. The stored name is `window_ambient_chat_color`.

![The conversation with the chat's color and with the accent, night](images/polish-ambient-color/chat-color-default.png)

![The new checkbox in Chat Settings](images/polish-ambient-color/chat-color-switch.png)

Checked with a disposable `-testagent` scenario in the real main window,
hidden, offline, with made-up chats, transparency on, Debug build at 100%,
day and night: 88 checks pass in each.

| Row | Result |
| --- | --- |
| Default | Pass. The switch is off; chats of all seven colors give the list's accent. |
| Switch on | Pass. The open chat takes its color at once, each of the seven colors gives its own tint, and text keeps its contrast on each. |
| Switch off again | Pass. The accent returns at once, for the open chat and the next ones. |
| Settings | Pass. The checkbox sits under the soft color one, unchecked; checking and unchecking it stores the value and changes the open chat. |
| Soft color off | Pass. The new checkbox hides, and shows again with the soft color. |

Not checked: other scales, a signed-in account, and the optimised build.

## Review

An independent review found no crash. Fixed after it:

- The loading rows would have wiped the chat list while they faded.
- At night the tint went away above about 65% transparency.
- The card's corners kept an old frame of the glow.
- The glow could stay in the middle of its pass after the window came back from
  the tray.

## Known limits

- With two windows, both take the color of the chat in the active one.
- A few colored words that were already below 4.5:1 on a see-through panel, such
  as "Draft" and the red of dangerous actions, lose up to a tenth more: 2.30 to
  2.11 for "Draft" at night, in the worst case.
- The reference's grain was not built. It called it optional, and most solid
  places would not have it.

## Not checked

- Two windows on two monitors.
- The glow on a 4K window; its cost was measured at 1000 x 700 at 200%.
