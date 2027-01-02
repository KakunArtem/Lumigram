# Raised chat panel: reference

Date: 2027-01-01. Status: the user chose both panels raised, as in C, with the
background as it is today, as in A. It is
[built](../../checks/shell-layout.md#raised-panels-2027-01-01), and they
approved the look on 2027-01-02. Index: [visual polish references](../README.md).

The user sent a night screenshot with the edge between the chat list and the
chat marked, and asked to make the chat panel like the message field, "a bit
more raised", with a mockup before any implementation.

## Files

- [Try it](raised-chat.html): today and three proposals at real size, with a
  Night and Day switch. Standalone; it needs the checkout for the font. The
  names and messages are made up.
- Still pictures: [night](raised-chat.png), [day](raised-chat-day.png), and
  the edge between the panels at twice the size, [night](edges.png) and
  [day](edges-day.png).

![Today and the three proposals, night](raised-chat.png)

![The edge between the panels at twice the size, night](edges.png)

## What is drawn

| Window | Chat | Chat list | Behind the panels |
| --- | --- | --- | --- |
| Today | Flat, 14 px corners | Flat, 14 px corners | As in the screenshot; 6 px at the window's edges, 4 px between |
| A. The field's shadow | The field's shadow, 18 px corners | As today | The same color; 10 px everywhere |
| B. Shadow and a darker background | As A | As today | A step darker; 10 px everywhere |
| C. Both panels raised | As A | As the chat | As B |

The shadow is the field's own, from
[DESIGN.md](../../DESIGN.md#elevation). No light line is drawn along the top:
the user had it removed on 2026-12-23.

## Found while drawing

- In the user's screenshot the panels are `#293038` and the gap is `#282C31`,
  so they are almost the same color. The field is `#21282F` on `#293038`: it
  stands out by its fill as well as its shadow.
- At night the shadow alone is faint in a gap that dark, which is why B and C
  also darken the background.
- With today's 4 px and 6 px gaps most of the 16 px shadow is cut off. At
  10 px its lower part is still cut by the window's edge.

## Proposals, not decisions

- The 10 px gaps, the 18 px corners and the darker background (`#1B1F23` at
  night, `#D9DFE4` by day).
- Night colors come from the screenshot; day colors are estimates. The sheet
  is opaque, so how the darker background looks over a real desktop, and with
  the window transparency slider, has to be judged in the app.
- The folder column and the third column are not drawn. In C they would follow
  the panel they belong to.
