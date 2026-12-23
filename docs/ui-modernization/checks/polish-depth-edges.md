# V1 depth and edges checks

Date: 2026-12-23. Done: built with the two fixes from the user's first look,
and approved by the user the same day. Plan:
[depth and edges](../plans/2026-12-23-polish-depth-edges.md). Reference:
[V1 record](../polish-references/v1-depth-edges/README.md). Values:
[DESIGN.md](../DESIGN.md#elevation).

Built on `a8334effca` with `lib_ui` `2a3dc83b`.
Windows: 11 Pro, build 26300.
Interface scale: 100%, 125%, 150% and 200%.

## What changed

With the Soft Panels layout on, the message field, the floating date and the
jump buttons have the two-layer shadow. At night panels, bars, popup outlines
and those three also had a light line along the top edge, which was
[removed later the same day](#no-light-line-at-night-2026-12-23).

The chat list is a full container like the chat panel: a 6 px margin at the
window's left edge, four 14 px corners and a border on every side. With the
folder column shown, the column and the list are one container; the thin line
between them stays as it was.

## How it was checked

A disposable `-testagent` scenario ran the unchanged build and the changed one
in fresh signed-out profiles, with the layout and window transparency each on
and off. It captured 24 pictures per run: the search field, a real join
requests bar, the message field's background at two heights, the date, the
jump buttons, a panel frame and a notification card, day and night. These are
the real painters over a made-up list, not a real chat, and they show what the
app paints, not the desktop.

The scroll test put the shadow over a real scroll area, scrolled it 40 steps
of 7 px each way, then grew, shrank and hid the field. It compared what the
window kept on screen with a fresh paint after every 10 steps and after each
change. The date test did the same while the date faded out, and after a
repaint of only the strip above it. It repeats the lists' repaint rules, since
the lists themselves need an account.

A second scenario opened the real main window, hidden, with a made-up session
and no messages. It checked the margins, corners and edges of both containers
with the folder column off, on and off again, one, two and three columns,
dragging both column edges, opening and closing the third column, and the
slide between sections. It ran at 100% and 150%, day and night, with
transparency on and off.

## Rows

| Row | Result |
| --- | --- |
| Solid parity | Pass. With the layout off, all 24 captures are identical before and after at every scale, with transparency on and off. |
| Change | Pass. With the layout on, the search field is unchanged. By day only the message field, date and jump buttons differ, with transparency on and off, so no light line is drawn. |
| Containers | Pass in all 8 runs of the real window, 124 to 135 checks each. |
| Scroll | Pass. No pixel left behind at any scale, and none in the control run without the shadow. A click in the strip above the field reaches the list. |
| Date | Pass. Nothing is left behind by the fade or lost above the date. With the old repaint rules 2146 to 8318 pixels stayed and 416 to 1444 were lost, so the test does see both faults. |
| Scale | Pass at all four scales. |
| Material | Seen in the captures only. Not seen over a real desktop. |
| States | The jump buttons at rest. Hover, slides, voice recording and an open bot keyboard were left to the user's look. |
| Contrast | One miss, below. |
| RTL | Not applicable: the app never switches the layout to right-to-left ([final record](final.md#matrix)). |
| Unit test | Pass: `test_window_material`, 198 checks. |
| Token list | Pass: 37 rows checked, no mismatch. |

![Two full containers, by day](images/polish-depth-edges/containers-day.png)

![Two full containers, at night](images/polish-depth-edges/containers-night.png)

![With the folder column, by day](images/polish-depth-edges/containers-folders-day.png)

These three are the real window at 150% over a drawn background, since the
app's own pixels are partly see-through.

![Before and now, by day](images/polish-depth-edges/depth-day.png)

![Before and now, at night](images/polish-depth-edges/depth-night.png)

The last two are at 200% with transparency on. By day panels and bars did not
change, so they are left out.

## Contrast

Computed from the captures at 100% and the text colors of the themes, since
the captures have no message text under the date.

| Text | Without shadow | In its darkest line |
| --- | --- | --- |
| Above the message field, night | 12.61 | 11.79 |
| Received message under the date, night | 14.25 | 6.70 |
| Sent message under the date, night | 6.81 | 4.35 |

The last value is under 4.5:1. It holds for one pixel line that touches the
date; from the next line on it is above 4.5:1. The message times were under
4.5:1 before this change (3.26 and 3.76) and fall to 2.32 and 2.24 in that
line. The date shows while scrolling and then fades.

## Review

A fresh reviewer read the whole change on 2026-12-23 and found no crash,
lifetime or layout-off fault. Fixed after it, with every capture and test run
again:

- In topics and replies the field's shadow fell on an open bot keyboard and on
  a suggested post's bar. It now goes around them and the field together, as
  in the main chat.
- A small repaint just above the date could erase the shadow's upper strip.

Left as they are:

- With window transparency on and the chat wallpaper kept, the field's shadow
  is hidden while one chat slides to another. Transparent chats are the
  default.
- The article viewer's scroll-to-top button shares the jump button's painter,
  so it has the light line at night too.
- The panel frame works out its light line on each repaint of its rim. The cost
  was not measured.

## The user's look

On 2026-12-23 the user looked at the built app by day with transparency on and
asked for two fixes. They chose option A from
[a picture of both](../polish-references/v1-depth-edges/fixes-first-look.png),
and both are built:

- The light line along the top of the panels was too noticeable. By day there
  is none now.
- The chat list panel needed its left side too, so that there are two full
  containers.

They then opened the build with both fixes and said "all good". They did not
name the night line or the shadows in a real chat one by one.

A fresh reviewer read the container change. Fixed after it: in a narrow window
with the folder column shown, an open chat left two notches against the
column. Left as they are:

- In a maximized window the outermost 6 px on the left are margin, so a click
  there no longer reaches a chat.
- Forcing the toolkit's right-to-left flag still puts the column drag handles
  in the wrong place, as recorded in [shell layout](shell-layout.md). The app
  never sets it.

## No light line at night (2026-12-23)

After approving V4 the user marked the top of both panels in a screenshot of
the dark theme and asked for what was done by day. The light line is now gone
at night too, from panels, bars, the message field, the date, the jump buttons,
the article viewer's button and popup outlines. The border is the same on all
four sides. Shadows are unchanged. Approved by the user
the same day ("Looks good").

![Before and now, with the corner enlarged](images/polish-depth-edges/night-edge.png)

| Row | Result |
| --- | --- |
| Night | Pass at 100% and 200%, with transparency on and off: the eight pictures of raised pieces differ only along their top edges. The search field is unchanged. |
| Day, layout off | Pass: identical before and after. |
| Main window | Pass in 4 runs at 150%, 124 to 135 checks each. The top edge is `#2F3842`, from `#585F68`. |
| Unit test and clean build | Pass: `test_window_material`, 227 checks; no errors, and no test code in the app. |
