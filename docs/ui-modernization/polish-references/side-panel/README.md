# Side menu as a floating panel: reference

Date: 2026-12-28. Status: the user chose B, "Floating", the same day; it is
[built](../../checks/navigation-rail.md#floating-main-menu-2026-12-28) and waits
for the user's look. Index: [visual polish references](../README.md).

The user sent a screenshot of the open side menu and asked to make it "like a
separate window, like parts in main window", then asked for a mockup before
any implementation.

## Files

- [Try it](side-panel.html): today's menu and three proposals, each at real
  size over a 640 px wide window, with a button that closes and opens all four
  and a Night and Day switch. Standalone; it needs the checkout for the font.
  The name and the chats are made up.
- Still pictures: [night](side-panel.png), [day](side-panel-day.png), and the
  top left and bottom left corners at twice the size, [night](corners.png) and
  [day](corners-day.png).

![Today and the three proposals, night](side-panel.png)

![Corners at twice the size, night](corners.png)

## What is drawn

| Window | Menu |
| --- | --- |
| Today | Glued to the left, top and bottom of the window. Right corners 14 px, no border. The dim starts at the menu's right edge. |
| A. In the same frame as the panels | 6 px from the left and bottom and 0 px from the title bar, as the chat list is. All four corners 14 px, a 1 px border, the two-layer shadow. |
| B. Floating | 10 px from every edge, the title bar included. The same corners, border and shadow. |
| C. Floating, as tall as its rows | As B, but the panel ends under the last row; the app name and version sit right under the rows. |

In A, B and C the dim covers the whole window body, the gaps around the menu
included. The width (274 px), the rows, their cards and the slide in from the
left are the same as today in all four.

## Proposals, not decisions

- The gaps (6 px in A, 10 px in B and C) and the border strength are the
  mockup's own; the corners, the border width and the shadow are the
  [panel values](../../DESIGN.md) the main window already uses.
- C changes more than the look: with many accounts or a short window the
  panel would grow to the window's height and scroll, as today.
- The mockup draws the menu opaque. In the app it keeps its popup fill.

## The user's choice

- 2026-12-28: "Build B, floating. 10 px from every edge, title bar included;
  full height stays."
