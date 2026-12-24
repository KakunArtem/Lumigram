# Checks with a made-up session

Date: 2026-12-24. Commit: `275a8ebfc2`. Windows: 11 Pro, build 26300.

Many rows in the component records were left as not verified because this
machine has no test account. A made-up, offline session can show part of them.
A disposable `-testagent` scenario filled it with chats, messages, photos and
settings, and took pictures of what the app paints in a hidden window. It proves
neither how the desktop shows through nor anything that needs a server.

![A chat by day](images/made-up-session/chat-day.png)

![A chat at night](images/made-up-session/chat-night.png)

The states come from this survey and from the scenarios of the
[second round of buttons](polish-buttons-second.md) and the
[newer screens](polish-newer-screens.md). The survey ran at 100% and 200%, day
and night, with transparency, without it and with the layout off: 12 runs, each
with its 5 checks passing. The rest is by eye on a part of the pictures. No
defect was seen.

| Record | Seen here |
| --- | --- |
| [Chat list](chat-list.md) | Names, previews, times, senders, counters, a chat marked unread, a draft, pinned chats, a forum row on hover, a narrower list, one column, the archive row, search by topic while it loads |
| [Composer](composer.md) | One line, twelve lines, a reply, the send button, the emoji panel above it |
| [Conversation chrome](conversation-chrome.md) | The header of a chat and of selected messages; pinned messages, the admin log and a topic's screen |
| [Messages](messages.md) | Incoming, outgoing and grouped bubbles, a reply, a quote, code, a spoiler, a photo, an album, reactions, selection |
| [Foundations](foundations.md) | Switching day and night with a chat and with settings open, and back |
| [Navigation rail](navigation-rail.md) | The rail with counters, the main menu |
| [Shared controls](shared-controls.md) | Main, notification and chat settings: toggles, sliders, checkboxes, color choices; a profile |
| [Transient surfaces](transient-surfaces.md) | The emoji panel, the contacts box while it loads |

## Still not verified

Voice and video messages, GIFs, stickers, link previews, typing and online
states, autocomplete, context menus, dragging, touchpad swipes, the list at its
narrowest with pictures only, menu fades, two monitors, and all contrast
measured on the real desktop.
