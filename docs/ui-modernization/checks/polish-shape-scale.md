# V2 shape scale checks

Date: 2026-12-23. Done: the values are changed, the automated checks pass and
the user approved the result. Plan:
[shape scale](../plans/2026-12-23-polish-shape-scale.md). Reference:
[V2 record](../polish-references/v2-shape-scale/README.md). Values:
[DESIGN.md](../DESIGN.md).

Built on `1871029781` with `lib_ui` `2a3dc83b`.
Windows: 11 Pro, build 26300.
Interface scale: 100%, 125%, 150% and 200%, set with `-scale`.

## What changed

`softPanelsBarRadius`, `dialogsSoftPanelsSearchRadius`,
`themeEditorSoftSampleRadius` and the `borderRadius` of
`dialogsFilterSoftPanels` went from 9 px to 10 px. Nothing else in the app
changed.

## How it was checked

A disposable `-testagent` scenario ran the unchanged build and the changed one
in signed-out throwaway profiles, with the layout and window transparency each
on and off. It captured:

- the chat list's search field with its pill, at rest and focused, day and
  night: the real field style and painter, not the chat list itself. The
  painter was told the field is focused; the field did not have the focus;
- a real join requests bar, day and night;
- the real theme editor, by day.

The captures were compared pixel by pixel. For the field and the bar a second
copy, with a 12 px square over each corner, showed whether anything else had
moved. These are captures of what the app paints, not of the desktop.

## Rows

| Row | Result |
| --- | --- |
| Solid parity | Pass. With "Use Soft Panels layout" off, all 13 captures are identical before and after at every scale, with transparency on and off. They are five distinct pictures, since the old look has no separate focused pill and the covered copies come from the others. |
| Change | Pass. With the layout on, all seven captures differ, and only at the corners: the copies with covered corners are identical, and the theme editor differs only in the sample column. |
| Scale | Pass. At all four scales the outline follows the fill and the focus stroke follows the outline, with no notch. |
| Material | Seen in the captures only. Not seen over a real desktop. |
| States | The search field at rest and focused. The rest was left to the user's look. |
| Contrast | Not applicable: no color changes. |
| RTL | Not applicable: the app never switches the layout to right-to-left ([final record](final.md#matrix)). |
| Token list | Pass: 38 rows checked, no mismatch. |

![Search field and bar by day, before and after](images/polish-shape-scale/search-and-bar-day.png)

![Search field and bar at night, before and after](images/polish-shape-scale/search-and-bar-night.png)

Both pictures are at 200% with transparency on.

## Repeated runs

The first comparison at 100% was thrown away. In some runs of a profile used
for the third or fourth time, the night step was painted with the day palette,
with the layout off as well as on. Running the same build again moved this to
other profiles, so it is not from the change. The cause was not found; the
scenario's theme editor step leaves an edited palette in the profile, which is
a suspect. The 100% row comes from fresh profiles, like the captures from
before the change. The other scales did not show it,
but their profiles were used only twice.

## Not captured

The contact status, business bot, topic reopen and paid message bars, which get
the same corner from `AddBarFrame`; the pinned, call, translate, sponsored and
more chats bars, which paint through the same `PaintBar` as the requests bar;
and a real chat list.

## Review

A fresh reviewer read the whole change on 2026-12-23, repeated the comparisons
and found nothing to fix in the style values. Its corrections to this record,
the plan and `DESIGN.md` are in. The main one: topic tabs do not have this
corner, so the user was not asked to look at them.

## The user's look

On 2026-12-23 the user was asked to look at the search field, a pinned message
bar, a contact status bar and the theme editor's samples in the built app, and
answered "all good". They did not name the places one by one. They also asked to
be shown a reference of how it should look next time.
