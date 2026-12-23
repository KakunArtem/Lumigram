# V7 rail icon checks

Date: 2026-12-23. Built with the user's choices, 2 px lines (1A) and a filled
open folder (2A), and approved by the user the same day. Plan:
[rail icons](../plans/2026-12-23-polish-rail-icons.md). Reference:
[V7 record](../polish-references/v7-icons/README.md).

Built on `b23fe849b2`; `lib_ui` did not change.
Windows: 11 Pro, build 26300.
Interface scale: 100%, 125%, 150% and 200%.

## What changed

With the Soft Panels layout on, the 31 folder icons are lines. The open folder
keeps today's filled icon, so it differs by shape as well as color.

![The folder column before and after, day and night](images/polish-rail-icons/column-before-after.png)

The icon picker, the folder list in settings, the "Add to folder" menu, the
picture in a shared folder's box and the optional favorite button follow.

![The other places](images/polish-rail-icons/other-places.png)

The folder tabs above the chat list, the white icon on the blue circle and
folders with their own emoji are as before.

## How it was checked

A disposable `-testagent` scenario opened the real main window, hidden, with a
made-up session and a folder for every icon. It painted each icon and compared
it with its own SVG file, so a swapped or missing one fails, and looked each
one up by its emoji. It then captured the column with a folder open, with one,
two and three digit badges on every icon, with a locked folder, with icons
only and in the middle of a move between folders, and the other places above.
On the unchanged build the 61 icon checks failed.

A separate script cut the badge's outline out of all 31 drawings, old and new,
at the four scales and listed the pieces left over.

The captures show what the app paints, not the desktop, and the chats and
folders are made up.

## Rows

| Row | Result |
| --- | --- |
| Icons | Pass. All 31 match their files, at every scale, day and night. |
| Runs | 16 of 16 pass: layout on and off, day and night, at four scales; 128 checks each with it on, 98 with it off. |
| Solid parity | Pass. With the layout off, the column and the menu are identical before and after at every scale, day and night. The animated loading rows beside the column differ from run to run. |
| Badges | Pass after a fix. The megaphone's sound wave left a stray fleck beside a badge; it is shorter now. What is left of other icons, such as the robot's ear and the cap's tassel, is the same kind of piece the filled ones leave. |
| Lock | Pass. No stray piece beside the lock, with icons only. |
| Move between folders | Pass. The icon changes at once while the highlight glides, as its color does. |
| 100% scale | Seen in the captures. Every icon stays readable. |

## Review

An independent review of the change found no crash and no wrong icon. Its three
findings were fixed: the fleck beside the badge, a filled "All chats" in the
shared folder's picture, and the filled icon of the favorite button.

## Found, not changed

In the light theme the shared folder's picture still has the old dark column,
so its names are hard to read. It was so before V7, with the layout on or off.
