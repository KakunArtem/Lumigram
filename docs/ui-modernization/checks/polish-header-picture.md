# V6 header picture checks

Date: 2026-12-23. Done: built, checked and approved by the user the same day. Plan:
[header picture](../plans/2026-12-23-polish-header-picture.md). Reference:
[V6 record](../polish-references/v6-header-heading/README.md). Values:
[DESIGN.md](../DESIGN.md).

Built on `988cc7bedf` with `lib_ui` `2a3dc83b`.
Windows: 11 Pro, build 26300.
Interface scale: 100%, 125%, 150% and 200%.

## What changed

With the Soft Panels layout on, the conversation header shows the chat's
picture left of its name: 38 px, 12 px from the panel's edge, 10 px before the
name. Narrow windows, chats in their own window and the Recent Actions page
showed it at 42 px and now use 38 px too. Topics still have none.

The picture passes the mouse through to the header, so a click on it is a click
on the header. For screen readers it was a button that did nothing when
pressed. It now opens what a click opens. That part applies with the layout on
or off.

![Before and now, by day](images/polish-header-picture/headers-day.png)

![Before and now, at night](images/polish-header-picture/headers-night.png)

![The whole window, by day](images/polish-header-picture/window-day.png)

![The whole window, at night](images/polish-header-picture/window-night.png)

## How it was checked

A disposable `-testagent` scenario opened the real main window, hidden, with a
made-up session, people, groups and a topic. It captured 13 headers and their
windows before and after, day and night, with the layout on and off. It
measured the picture and the name, clicked the picture's place, and pressed
the picture the way a screen reader does. The captures show what the app
paints, not the desktop.

Early runs let the made-up account reach the server, which logged it out, and
some of those runs crashed. The test also deleted its windows without telling
the app, which the app itself never does. The final runs stay offline, close
their windows properly and fail on any exit code other than 0.

## Rows

| Row | Result |
| --- | --- |
| Runs | Pass: 20 of 20, 93 checks each with the layout on and 49 with it off. Before the change 39 checks failed with it on, as expected. |
| Solid parity | Pass. With the layout off, all 104 header captures were identical before and after. In the final offline runs the 8 captures of a separate window differ, since they read "connecting..." instead of the last seen time. |
| Change | Pass. With the layout on, the headers without a picture (topic, selecting, search, reporting) are identical. |
| Long name | Pass. It ends before the first button. |
| Selecting, search, reporting | Pass. The picture leaves with the name and returns with it. |
| Click and press | Pass. Both open the profile. |
| Scale | Pass at all four scales. |
| Material | Pass with transparency on and off, the latter at 100%. Not seen over a real desktop. |
| RTL | Not applicable: the app never switches the layout to right-to-left ([final record](final.md#matrix)). |
| Token list | Pass: 38 rows checked, no mismatch. |

## Review

A fresh reader found no crash, stale state or placement fault, and two small
gaps: the Recent Actions page kept 42 px, and the picture did nothing when
pressed by a screen reader. Both are fixed.

Left as it is: the small preview of a theme that is about to be applied still
draws its header without a picture.

## Not checked

Real chats need an account: real photos, online and typing states, stories
around a picture, and channels and bots were left to the user's look. The user
shared a picture of Saved Messages and said "All looks good", without naming
the other states.
