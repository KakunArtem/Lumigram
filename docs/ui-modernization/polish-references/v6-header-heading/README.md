# V6 Header and heading: visual reference

Date: 2026-12-22. Status: the header picture is
[built](../../checks/polish-header-picture.md) and approved; the heading is
not taken. Index:
[visual polish references](../README.md).

Two places where the built window still differs from the approved mockup: the
conversation header shows no picture of the chat, and the chat list has no
heading. Both add to the layout, so they are kept apart from the restyling in
the other sheets.

## Files

- [Reference sheet](header-heading.html): standalone, needs the checkout for
  the font.
- [Screenshot](header-heading.png) of the sheet, rendered at 100% by headless
  Chrome on Windows.
- [Header picture](header-picture.png) ([source](header-picture.html)), at
  200%: the header today and new, day and night, the special headers, and the
  choice of size for narrow windows. The user chose A, 38 px.

## Panels

| Panel | What it pins |
| --- | --- |
| A. Conversation header | The header today and with a 38 px picture 12 px from the edge, day and night. |
| B. Chat list heading | Today's single row, the mockup's "Chats" title with a compose button, and a title that shows the folder name with no new action. |
| C. What each option changes | What is built, the behavior change and a suggestion per option. |

## Findings

- **The header already has the picture.** `TopBarWidget::refreshInfoButton`
  creates a picture button for every chat. It is shown only in the one-column
  layout or outside the primary window, and it passes clicks through to the
  bar. Showing it in the normal layout is one condition and a style.
- **The mockup's compose button has no action behind it.** Upstream starts a
  group, a channel or a contact from three main menu entries. A compose button
  would need a new menu, which is a behavior change.
- **Row sizes already match.** An earlier reading of the live window suggested
  smaller rows and pictures than the mockup. That capture was scaled to about
  80%. `defaultDialogRow` is 62 px high with a 46 px picture, as the mockup.

## Needs from the user

- The header picture: answered on 2026-12-23, yes, at 38 px everywhere.
- The heading: keep the single row (suggested), or take the mockup's heading
  with the 44 px it costs.

## Notes

- Pictures are drawn as initials on a gradient. The build shows the chat's
  real picture.
- The list in panel B is drawn without the folder rail. With folders, today's
  menu button is in the rail and the search field takes the whole row.

![V6 header and heading reference](header-heading.png)
