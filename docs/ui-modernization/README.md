# Telegram Desktop UI modernization

Status: the Soft Panels visual baseline is approved and
[saved in the repository](reference/README.md). An
[implementation architecture and phased plan](implementation-plan.md) is
proposed, with a [component architecture](architecture.md) and
[one plan per component](plans/README.md). Implementation is underway at the
user's request. Progress and open decisions are tracked in the architecture's
[Progress](architecture.md#progress) section.

## Purpose

Modernize the UI of this fork of the official Telegram Desktop client, with
Windows 11 as the design target.

## Direction from the user

- Use Telegram's macOS client UI elements as visual inspiration.
- Use Windows 11-style translucency in place of Liquid Glass.
- Use the Soft Panels concept, with thinner borders and translucent contact
  and conversation panels. This revises the earlier opaque-canvas preference.
- Keep message content and inputs readable against the material.
- Use the user's existing Windhawk theme setup as a visual reference for the
  desired Windows appearance.
- Use the [readable Soft Panels mockup](explorations/README.md) as the
  appearance target, rather than choosing between Acrylic and Mica first.
  Acrylic is the working guideline for now (2026-10-28).
- Phase 1 result (2026-11-06): go with Acrylic. The manual rows of the
  [prototype results](decisions/2026-10-native-backdrop.md) are waived.
- Focus on Windows for now: the Soft Panels layout and material are judged and
  built for Windows, and macOS and Linux keep the upstream look (2026-10-30).
- Platform and setup (2026-10-31): material needs Windows 11 22H2 (build
  22621) or later; it is refused while the system window frame is on; `lib_ui`
  and `lib_base` are forked as `KakunArtem/lib_ui` and `KakunArtem/lib_base`,
  branch `soft-panels` (`lib_base` went back to upstream on 2026-11-28, below);
  `lib_ui`'s default styles stay upstream, and Soft Panels uses parallel app
  styles and fork flags.
- Font (2026-11-07, replacing the 2026-10-31 choice of the system font): Default
  stays Open Sans under Soft Panels, because the user found Segoe UI hard to read
  in the real window.
- Look (2026-10-31): Telegram's notifications and separate panels take the popup
  shape (radius 12, the Popup border, opaque); the day theme rail becomes a
  light rail with readable labels and the mockup's light selected pill.
- Mockup values adopted (2026-10-31): rail width 64 px, chat header height
  56 px, bubble radius 14 px, and a light selected chat row with normal text
  colors instead of the accent-filled row.
- Kept as Telegram has them (2026-10-31): night theme unread badge fills,
  text fields with a bottom line, filled buttons 34 px high, and today's field
  bottom lines and slider tracks.
- Popup Acrylic (2026-11-08): go, with popup menus filled at 80 % instead of
  the Popup role's 97 %; the option stays experimental until C15. Menus that
  host the reaction strip keep the drawn look (2026-11-09).
- Order (2026-11-08): Telegram's notifications (C19 Task 2) moved ahead of the
  rest of C14.
- Defaults (2026-11-13): window transparency is on by default, and with it the
  chat area shows the frosted material instead of the wallpaper. Soft Panels is
  a regular setting, "Use Soft Panels layout", on by default. Popup Acrylic is
  a regular setting, "Use transparency in menus", shown where transparency can
  run, on by default. Values stored by earlier builds are kept.
- `lib_base` (2026-11-28): follows upstream `desktop-app/lib_base` with no
  fork branch, since the redesign changes nothing in it; the v7.4.4 merge had
  already pointed it back at upstream. Only `lib_ui` is forked.
- Visual polish (2026-12-22): with the build stable, the user asked what could
  be improved visually and asked for references before any implementation.
  After seeing them the user said they like all of the ideas, asked for the
  buttons to be softer and maybe smaller, and chose option 2 with 10 px
  corners from the buttons reference. The user then asked for a high-level
  implementation plan with the references linked. The choices they made
  since are in the [polish plan](polish-plan.md); all of it is built and
  approved as of 2026-12-24.
- Shape scale (2026-12-23): the 9 px corners become 10 px. Boxes stay at 8 and
  menus at 12. The fork's radii and insets are kept as a list in
  [DESIGN.md](DESIGN.md).
- Depth and edges (2026-12-23): a two-layer shadow under the message field,
  the floating date and the jump button. The chat list is a full container. A
  light line along the top edge of panels and bars was built and then removed,
  first by day and then at night, because the user found it too noticeable.
  Built from the
  [depth and edges plan](plans/2026-12-23-polish-depth-edges.md); the
  user approved it after two fixes ([checks](checks/polish-depth-edges.md)).
- Raised panels (2027-01-01): the user asked for the chat panel to look raised
  like the message field. From a
  [mockup](polish-references/raised-chat/README.md) they chose to raise both
  panels and leave the background as it is; it is
  [built](checks/shell-layout.md#raised-panels-2027-01-01), and they approved
  the look on 2027-01-02.
- Header picture (2026-12-23): the chat's picture left of its name in the
  conversation header, 38 px everywhere. Built from the
  [header picture plan](plans/2026-12-23-polish-header-picture.md) and approved
  by the user ([checks](checks/polish-header-picture.md)).
- Selected chat (2026-12-23): a light accent tint over the panel, for the open
  chat and the selected folder, in place of the solid light blue the user found
  too bright. Built and approved by the user
  ([checks](checks/chat-list.md#light-tint-2026-12-23)).
- Motion (2026-12-23): the highlight glides to the next chat or folder in
  180 ms, and sliding bars start fast and settle; menus stay instant. Built from
  the [motion plan](plans/2026-12-23-polish-motion.md) and approved by the user
  ([checks](checks/polish-motion.md)).
- Branded screens (2026-12-23): Lumigram's own icon on the sign-in start screen
  and in the About box, and a faint letter with no chat open; smaller Forward
  and Delete buttons while messages are selected. The user chose the looks;
  built from the [V4 plan](plans/2026-12-23-polish-branded-surfaces.md)
  and approved by them ([checks](checks/polish-branded-surfaces.md)).
- Folder icons (2026-12-23): 2 px line icons in the folder column, with the open
  folder filled. The user chose both; built from the
  [V7 plan](plans/2026-12-23-polish-rail-icons.md) and approved by them
  ([checks](checks/polish-rail-icons.md)).
- Ambient color (2026-12-24): a faint tint of the open chat's color in the
  conversation and of the accent in the chat list, and a slow glow on the lock
  and start screens, with a setting to turn them off. Built from the
  [V5 plan](plans/2026-12-24-polish-ambient-color.md)
  ([checks](checks/polish-ambient-color.md)) and approved by the
  user. On 2026-12-27 the user said the chat's own color looks off and asked
  for it to be off by default behind a switch: the conversation now takes
  the accent like the chat list, and "Tint each chat with its own color"
  [turns the old look on](checks/polish-ambient-color.md#chat-color-off-by-default-2026-12-27).
- Second round of buttons and newer screens (2026-12-24): 36 px wide box
  buttons, the floating strip under topics, pinned messages, the admin log and
  search, and News and search panels without solid blocks. Built from
  [two](plans/2026-12-24-polish-buttons-second.md)
  [plans](plans/2026-12-24-polish-newer-screens.md) and approved by the user.
- Animation (2026-12-24): with the polish plan finished, the user asked to
  investigate animation improvements, with a toggle that turns advanced
  animations on or off and performance considered first, and supplied
  [nutlope/hallmark](https://github.com/nutlope/hallmark) and
  [lucasmarkes/hairline](https://github.com/lucasmarkes/hairline) as
  references. The [research](research-animation.md) holds findings and
  proposals. After trying the candidates on a
  [page](animation-references/README.md) the same day, the user chose all four
  groups and asked to plan everything, with prototypes for the menu, the
  media viewer and wheel scrolling. The [animation plan](animation-plan.md)
  orders that work; its other choices are still proposals. The user then
  asked for each workstream's plan to be written and built, one after
  another, without waiting for approvals, while away. The
  [baseline](checks/animation-baseline.md) was measured in a Debug build,
  because the Release dependencies are not built; rebuilding them is the
  user's decision. The "Advanced animations" switch is
  [built](checks/animation-switch.md); its look waits for the user. The
  [pacing](checks/animation-pacing.md) of tabs, toasts, dialogs and jumps
  is built too; its feel waits for the user. So is the
  [small new movement](checks/animation-small.md): the highlight on a
  spring, gliding small tabs, press feedback, the jump counter and the
  sliding reply strip. On 2026-12-26 the user found the highlight too
  slow when clicking chats quickly; it now
  [moves faster](checks/animation-small.md#fast-clicking-2026-12-26). On
  2026-12-27, after trying the optimised build, they said the lag is still
  there and more speed would not help, and asked for a mockup; from the
  [moving mockup](polish-references/selection-press/README.md) they chose
  the glide that starts when the mouse button goes down, which is
  [built](checks/animation-small.md#glide-on-press-2026-12-27) and waits
  for their look. In the published beta23 they found that fast clicks sent
  the highlight to a chat and back; clicks that slide off their chat
  [now open it](checks/animation-small.md#clicks-that-slide-off-2026-12-27).
  And the
  [larger transitions](checks/animation-larger.md): dialogs that grow as
  they fade, chats sliding to their new place in the list, and, in a
  translucent window, a screen change by a short move and a fade. The
  three prototypes are built behind experimental options that are off, each
  with a record: [menu items fading in](decisions/menu-item-fade.md),
  [a photo growing into the viewer](decisions/viewer-open.md) and
  [smooth wheel scrolling](decisions/wheel-scrolling.md). Whether any of
  them stays is the user's decision after trying it.
- Name (2027-01-02): the app is renamed from Lumigram to Ruho, chosen by the
  user from [three drawn finalists](polish-references/app-name/README.md). The
  line "modern UI for Telegram" goes with the name. The
  [rename plan](plans/2027-01-02-rename-ruho.md) lists every place; the code,
  strings, installer, workflows and documents are renamed and the
  [icons](polish-references/app-icon/README.md) are redrawn with an R that is
  also a cat; the Microsoft Store package is open.

The approved reference remains the earlier baseline; the readable mockup
refines it. Detailed element states, the final native material and
implementation details remain under discussion.

## Supplied reference

[Translucent Explorer11 - Windows 11 File Explorer styling guide](https://github.com/ramensoftware/windows-11-file-explorer-styling-guide/blob/main/Themes/Translucent%20Explorer11/README.md)

The user supplied this link as an example of their Windhawk theme setup. The
initial review is recorded in [the research brief](research-translucent-explorer11.md).
Windhawk is a visual reference; no new runtime dependency has been selected.

## Current scope

Refine the selected concept into visual elements, starting with translucent
panels, contacts/search, conversation chrome, messages and the composer. The
user explicitly chose visual refinement before changes to the Qt client.
The user then requested a general implementation plan, to be split into
smaller plans later, then requested implementation. Execute the component
plans in order and keep incomplete acceptance checks visible in the tracker.

## Decisions for later

- Which macOS client screens and elements should guide the redesign.
- Which Telegram surfaces should change first. A proposed order is in
  [the design directions](design-directions.md).
- The final native Windows material, tint strength and technical
  implementation. The mockup is the target and Acrylic the working guideline.
- Minimum text contrast and material fill behind text; the reference falls
  short in places, as the [readability check](design-directions.md#readability-check-of-the-approved-reference)
  records.
- Chat wallpaper and custom theme behavior on the translucent conversation
  panel.
- Behavior when translucency is unavailable or disabled (the minimum build
  is decided above).

## Working documents

This brief is the entry point for the redesign documentation. Current documents:

- [Translucent Explorer11 research and library assessment](research-translucent-explorer11.md).
- [Proposed UI element map and redesign sequence](element-map.md).
- [Visual concept alternatives](design-directions.md).
- [Approved Soft Panels reference, preview and screenshots](reference/README.md).
- [Readable Soft Panels exploration](explorations/README.md), a proposal that
  addresses the readability check and behavior gaps.
- [Implementation architecture and phased plan](implementation-plan.md).
- [Component architecture](architecture.md): the 16 components, their
  contracts and dependencies, expanding the roadmap. It is the main document
  for tracking progress and open decisions.
- [Component plans](plans/README.md): one implementation plan per component,
  in execution order.
- [Component visual references](component-references/README.md): what each
  component changes, isolated from the mockup, for every planned component.
- [Visual polish references](polish-references/README.md): proposals for
  raising the visual quality of the finished build, each beside today's look.
- [Visual polish plan](polish-plan.md): the roadmap that turns those
  proposals into workstreams, with their order, open decisions and progress.
- [Animation improvements research](research-animation.md): the supplied
  repositories, current trends, the app's animation engine, performance
  rules, a proposed "Advanced animations" switch and candidate animations.
  The candidates can be tried on a [page](animation-references/README.md).
- [Animation plan](animation-plan.md): the roadmap that turns the candidates
  into workstreams, with their order, prototypes, open decisions and progress.
- [Design values](DESIGN.md): the radii, insets and row sizes Soft Panels
  uses. Pick from it before adding a new number. The [shape scale
  checks](checks/polish-shape-scale.md) record its last change.
- [Shared controls, foundations and separate windows](shared-elements.md):
  the elements no plan covered, grouped as C17 to C19, each with a plan.
- [Windows runbook](windows-runbook.md): the first steps on the Windows
  machine, from the toolchain to Phase 1.
- [Plan preflight](preflight.md): the plans checked against the pinned
  sources before implementation.
- [Toolkit fork](toolkit-fork.md): the `lib_ui` and `lib_base` forks, the
  branch rule and how to land changes and take upstream updates.
- [Native backdrop prototype results](decisions/2026-10-native-backdrop.md).
- [Popup Acrylic prototype results](decisions/popup-acrylic.md).
- [Surface roles evidence](checks/surface-roles.md) and
  [opaque paint ownership](checks/opaque-paint-audit.md).

The translucency scope above is confirmed. Other recommendations in these
documents remain proposals unless explicitly recorded as user decisions.
Add focused documents as future work produces designs or decisions.

Agent instructions for this directory are in [AGENTS.md](AGENTS.md).
