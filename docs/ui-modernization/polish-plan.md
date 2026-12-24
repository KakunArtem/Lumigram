# Visual Polish Implementation Plan

> **For agentic workers:** This is a roadmap of separate plans, one per workstream. Write each workstream's plan with superpowers:writing-plans just before it starts, then execute it with superpowers:subagent-driven-development or superpowers:executing-plans. Workstream plans use checkbox (`- [ ]`) steps.

**Goal:** Raise the visual quality of the finished Soft Panels build (softer and smaller buttons, one corner scale, depth, motion, a header picture, branded first screens, lighter rail icons and, last, ambient color) without changing Telegram's behavior.

**Architecture:** Eight workstreams, V1 to V8, one per reference sheet. Each follows the existing Soft Panels switch, takes its colors from the active palette at run time, and reaches the toolkit only through fork hooks that leave upstream unchanged when unset. Each lands on its own and leaves the app usable.

**Tech Stack:** C++20, Qt 6.11 Widgets with the Desktop App Toolkit (`lib_ui` fork, branch `soft-panels`), Telegram `.style` and palette files, PowerShell check tools in `docs/ui-modernization/tools/`.

**Spec:** the [visual polish references](polish-references/README.md): eight sheets, each with a record, a standalone HTML sheet and its screenshot. They are listed under [References](#references).

Date: 2026-12-22. Status: proposal for review. The order, the technical
approaches and every "plan assumes" entry are this plan's proposals. What
the user has decided is listed under [Decisions](#decisions). The redesign's
earlier [roadmap](implementation-plan.md) and
[architecture](architecture.md) stay in force; this plan adds to them.

---

## Scope check

The sheets cover independent parts of the interface, so the work is split
into one plan per workstream. A workstream plan is written just before the
workstream starts, from its sheet and from what the workstreams before it
established. Plans go in `plans/` as `YYYY-MM-DD-polish-<name>.md` and are
added to the [component plans index](plans/README.md).

| Order | ID | Workstream | Size | Starts when |
| --- | --- | --- | --- | --- |
| 1 | V8 | Buttons | Medium: three toolkit hooks, four places, a tint | [Done](plans/2026-12-22-polish-buttons.md) |
| 2 | V2 | Shape scale | Small: four style literals and a token list | [Done](plans/2026-12-23-polish-shape-scale.md) |
| 3 | V1 | Depth and edges | Medium: painting only | [Done](plans/2026-12-23-polish-depth-edges.md) |
| 4 | V6 | Header picture | Small: one condition and a style | [Done](plans/2026-12-23-polish-header-picture.md) |
| 5 | V3 | Motion | Medium: one new animation, one curve, one prototype | The user picks which motions |
| 6 | V4 | Branded surfaces | Medium: three screens | After V8; the user sets the scope |
| 7 | V7 | Rail icons | Artwork: 31 icons | [Done](plans/2026-12-23-polish-rail-icons.md) |
| 8 | V5 | Ambient color | Medium: one tint and one slow glow | [Built](plans/2026-12-24-polish-ambient-color.md), waits for the user's look |

Reasons for the order:

- V8 is first because it is the only sheet with a chosen look, and it was the
  user's own request.
- V2 follows at once: V8 already moves buttons to 10 px, and the minimal scale
  brings the last odd value (9) to the same 10.
- V1 comes after the corners are final, because each shadow is cached for one
  corner radius.
- V6 is small and stands alone. It can fill any gap.
- V4 waits for V8, since its sign-in step uses V8's button.
- V7 is mostly drawing, not code, and can be prepared in parallel.
- V5 is last: it has the most readability risk and should be judged on top of
  everything else.

## References

Each row links the record (what the sheet pins and what was found), the sheet
and its screenshot. "Build from" names the panels a workstream plan copies
its values from.

| ID | Record | Sheet | Screenshot | Build from |
| --- | --- | --- | --- | --- |
| V1 | [Depth and edges](polish-references/v1-depth-edges/README.md) | [HTML](polish-references/v1-depth-edges/depth-edges.html) | [PNG](polish-references/v1-depth-edges/depth-edges.png) | A highlight values, B two-layer shadow, D elevation levels |
| V2 | [Shape scale](polish-references/v2-shape-scale/README.md) | [HTML](polish-references/v2-shape-scale/shape-scale.html) | [PNG](polish-references/v2-shape-scale/shape-scale.png) | B "minimal" column, D token list |
| V3 | [Motion](polish-references/v3-motion/README.md) | [HTML](polish-references/v3-motion/motion.html) | [PNG](polish-references/v3-motion/motion.png) | A glide frames, C curve, D timing set |
| V4 | [Branded surfaces](polish-references/v4-branded-surfaces/README.md) | [HTML](polish-references/v4-branded-surfaces/branded-surfaces.html) | [PNG](polish-references/v4-branded-surfaces/branded-surfaces.png), [capture of today](polish-references/v4-branded-surfaces/today-start.jpg) | A start step, B glyph, C About head, D contrast and rules |
| V5 | [Ambient color](polish-references/v5-ambient-color/README.md) | [HTML](polish-references/v5-ambient-color/ambient-color.html) | [PNG](polish-references/v5-ambient-color/ambient-color.png) | A brightness-matched variant, D rules |
| V6 | [Header and heading](polish-references/v6-header-heading/README.md) | [HTML](polish-references/v6-header-heading/header-heading.html) | [PNG](polish-references/v6-header-heading/header-heading.png) | A header with the 38 px picture |
| V7 | [Icons](polish-references/v7-icons/README.md) | [HTML](polish-references/v7-icons/icons.html) | [PNG](polish-references/v7-icons/icons.png) | B rail, C stroke weight |
| V8 | [Buttons](polish-references/v8-buttons/README.md) | [HTML](polish-references/v8-buttons/buttons.html) | [PNG](polish-references/v8-buttons/buttons.png) | A right column, B night, D states and contrast, E sizes |

Earlier documents the workstream plans also read:

- The [readable exploration](explorations/README.md) and the
  [approved reference](reference/README.md): the appearance target. V1, V5,
  V6 and V7 each close a gap between it and the build.
- The [component references](component-references/README.md) of the parts
  each workstream touches: [shared controls](component-references/c17-shared-controls/README.md)
  and [transient surfaces](component-references/c14-transient-surfaces/README.md)
  for V8 and V2, [composer](component-references/c12-composer/README.md) and
  [conversation chrome](component-references/c11-conversation-chrome/README.md)
  for V1 and V6, [chat list](component-references/c10-chat-list/README.md)
  and [navigation rail](component-references/c9-navigation-rail/README.md)
  for V3 and V7, [info and settings](component-references/c15-info-settings/README.md)
  for V4, [foundations](component-references/c18-foundations/README.md) for
  V3 and V7.
- The architecture's [shared contracts](architecture.md#shared-contracts), in
  particular [element styling](architecture.md#element-styling-c9c15),
  [adjusted palette entries](architecture.md#adjusted-palette-entries) and
  [toolkit fork hooks](architecture.md#toolkit-fork-hooks).
- The [final record](checks/final.md) for what was checked in the build these
  workstreams start from.
- The galleries the user supplied as examples, and what was taken from each:
  [where the ideas came from](polish-references/README.md#where-the-ideas-came-from).

## Decisions

### Confirmed by the user

- 2026-12-22: after seeing V1 to V7 the user said they like all of the ideas.
  That approves the eight directions. It does not choose between the options
  inside a sheet.
- 2026-12-22: the buttons should be "a bit softer, maybe smaller", not "big
  and empty".
- 2026-12-22: for V8, option 2 with 10 px corners. Option 1 and the pill are
  not taken.
- 2026-12-22: for V8, the 10 px corner goes on every button that sets none of
  its own; the new sizes come first in sign-in, lock and the conversation
  action; box buttons keep 34 px; a box's confirming button gets the tint.
  Wide box buttons and the other tall buttons come later, screen by screen,
  for the reasons in the
  [V8 plan](plans/2026-12-22-polish-buttons.md#differences-from-the-sheet).
- 2026-12-23: for V2, minimal: 9 becomes 10, and boxes stay at 8. The token
  list is kept as [DESIGN.md](DESIGN.md) in this directory.
- 2026-12-23: for V1, the two-layer shadow under the message field, the date
  and the jump button, and the top highlight: yes. After seeing it built: no
  highlight by day, and the chat list becomes a full container.
- 2026-12-23: no top highlight at night either, the same as by day.
- 2026-12-23: for V6, the picture in the header: yes, at 38 px everywhere,
  narrow and separate windows included.
- 2026-12-23: outside the workstreams, the open chat and the selected folder
  get a [light tint](checks/chat-list.md#light-tint-2026-12-23) in place of the
  solid light blue. V3's gliding selection moves this tint.
- 2026-12-23: for V4, the full start screen (1A), the faint letter with no chat
  open (2B) and always the Lumigram icon in the About box (3A), under Soft
  Panels only.
- 2026-12-23: smaller Forward and Delete buttons while messages are selected.
  Built with V4 as a follow-up to V8.
- 2026-12-23: for V3, the selection glide at 180 ms and the settling bars at
  their 150 ms. Menus stay instant.
- 2026-12-23: for V7, line icons of 2 px (1A), with the open folder filled
  (2A), under Soft Panels only.
- 2026-12-24: "implement all parts" and "run all other parts of the plan
  also", without questions, for the night. Taken as the go for V5, the
  [second round of buttons](plans/2026-12-24-polish-buttons-second.md) and
  [newer screens](plans/2026-12-24-polish-newer-screens.md). The look of all
  three is still the user's to judge.

### Open, with what this plan assumes

Each decision is the user's. The middle column is a proposal, so that the
plans can be written; an answer that differs changes the named workstream
only.

| ID | Decision | Plan assumes | Needed before |
| --- | --- | --- | --- |
| V6 | A heading above the chat list | No: the single row stays | Nothing; no work follows from "no" |
| V3 | Which motions | The slide curve and the selection glide. The menu fade only after its prototype | The V3 plan is written |
| V5 | Keep the tint and the glow as built, and on at first | Yes; one setting turns both off | V5 is called done |

## Global Constraints

The [ground rules](plans/README.md#ground-rules) of the component plans apply
to every workstream plan. These lines are added to them:

- With "Use Soft Panels layout" off, and on other platforms, the app looks
  and behaves exactly as before the workstream. Every change is chosen by
  `Ui::Material::SoftPanels()`, or `Ui::SoftControls()` inside `lib_ui`.
- No new palette keys. Tints, shadows and highlights are derived from existing
  entries at run time and follow `style::PaletteChanged()`, so custom and
  cloud themes work unchanged.
- Text reaches 4.5:1 and icons and large text 3:1 on the fill they sit on.
  The figures in the sheets come from the default day palette and the bundled
  night theme on mockup surfaces; a plan recomputes them with the build's own
  fills before it promises a number.
- Where Soft Panels needs a different value, add a parallel style object and
  choose it at the one place the style is passed in. Do not branch inside
  painting code.
- Every `lib_ui` change is a hook that leaves upstream behavior unchanged when
  unset. The plan that adds one adds its row to the architecture's
  [toolkit fork hooks](architecture.md#toolkit-fork-hooks). `lib_ui` changes
  land one workstream at a time.
- All motion stays behind the "Interface animations" setting
  (`anim::Disabled()`), and nothing loops in the main window.
- No action, menu, shortcut or state is removed or moved. A button may get
  smaller; what it does and how it is reached by keyboard stay.
- Sizes are the sheets' values at 100% and are style values, so they follow
  the interface scale.
- Product code is committed and pushed only when the user asks; every push
  needs the user's approval, the `lib_ui` fork first.

## Review Focus

Conditions the sheets do not draw and that are most likely to go wrong:

- **A theme with its own button colors.** The sheets use two palettes. The
  tinted button's label must be computed from the active palette until it
  reaches 4.5:1 on its hovered tint, never copied as a fixed color. The V8
  plan pins this with unit tests over several palettes.
- **Long labels in smaller buttons.** A label-width button grows with a
  translated label and never clips it; when two box buttons no longer fit in
  one row, the box's existing fallback still applies. The V8 plan checks a
  long-label language.
- **Scale and right-to-left.** A 1 px highlight, a cached shadow and a
  gliding fill each have to stay sharp and aligned at 125%, 150% and 200%
  and mirror in a right-to-left language.
- **Soft Panels off.** Styles compile for every platform, so an edit to a
  shared style value changes upstream's look. Each plan ends with a parity
  capture with the layout switch off.
- **Animations off, or a change in the middle of one.** With "Interface
  animations" off the selection switches in one frame as today. A second
  click during a glide, a scroll, or the list changing under it must end on
  the right row with no fill left behind.

---

## Verified codebase facts

Checked on 2026-12-22 at tdesktop `0ca6e1aa8a` and `lib_ui` `24fc8fe`. Paths
are relative to `Telegram/`. The sheets' records hold more.

| Area | Fact | Consequence |
| --- | --- | --- |
| Button shape | `Ui::RoundButton` (`lib_ui/ui/widgets/buttons.cpp`) uses the style's `radius`, or `st::buttonRadius` (4 px) when it is unset. The sign-in steps also use `st::buttonRadius` as a text inset. | The corner changes through a hook `RoundButton` reads, not by raising `buttonRadius`. |
| Button styles | 120 `RoundButton` styles. Sign-in is `introNextButton` (`intro/intro.style`), lock is `passcodeSubmit` (`window/window_lock_widgets.style`), box buttons come from the `Box` style's `button` and `buttonHeight` (`lib_ui/ui/layers/layers.style`), the sheet's single wide action was drawn from `backgroundConfirm` (`boxes/background_preview_box.style`), which is a three-button overlay; the real pattern is 13 box styles with `buttonWide`, each with its own button style. | Sizes change by parallel styles, place by place; wide box buttons need their own pass. |
| Conversation action | `ComposeButtonStyle()` (`chat_helpers/message_field.cpp`) returns `softPanelsComposeButton`, a `FlatButton` with transparent fills. `FlatButton` has no corner radius. | The pill inside the strip needs its own painting; the strip keeps the click. |
| Runtime fills | `Ui::ControlFill` and `Ui::SetSoftControlHover` (`lib_ui/ui/widgets/soft_controls.h`) already map a palette fill to a computed one under Soft Panels. `Window::Material::ReadableOver` (`window/window_material_fills.h`) raises a text color to a target contrast. | The tint and its label follow this pattern; the contrast code is reused. |
| Tests | `tests/test_window_material.cpp` with `cmake/test_window_material.cmake` tests the fill and contrast code. | Tint and label math gets unit tests there. |
| Odd radius | Three Soft Panels values are 9 px: `softPanelsBarRadius`, `dialogsSoftPanelsSearchRadius`, `themeEditorSoftSampleRadius`. | The minimal scale is these three and the search field's own `borderRadius`, which draws nothing today. |
| Shadows | `Ui::BoxShadow` (`lib_ui/ui/widgets/shadow.h`) blurs a shadow from a `BoxShadow` style (blur radius, offset, opacity) and caches it. Popup menus already paint their shadow with it, from the `PopupMenu` style's `shadow`. | V1 adds style values and paint calls, not a new shadow painter. |
| Composer | Painted in three places: `HistoryWidget`, the chat section in `history/view/history_view_chat_section.cpp`, and `ComposeControls::paintBackground`. `softPanelsComposeMargins` leaves 0 px above and 14 px below. | A composer shadow covers all three, and something outside the composer has to paint the part above it. |
| Header picture | `TopBarWidget::refreshInfoButton` creates the picture for every chat and shows it only in the one-column layout or outside the primary window. | V6 is one condition and a style. |
| Selection | The open chat's fill is painted per row in `dialogs/ui/dialogs_layout.cpp` from `Ui::Material::SelectedFill()`; the rail's pill is painted in `window/window_filters_menu.cpp`. Neither is animated. | The glide is a new animation owned by the list and by the rail. |
| Slides | `SlideWrap` (`lib_ui/ui/wrap/slide_wrap.cpp`) animates with `anim::linear` over `slideWrapDuration`. `anim::transition` is a plain function type. | The curve is a toolkit hook; a custom curve needs no new machinery. |
| First screens | The start step's cover is `Step::paintCover` with `introCoverIcon` (`intro/`). The empty conversation's pill is painted by `HistoryWidget`. The About box is `boxes/about_box.cpp`. Sign-in and lock already draw a card with `Window::SoftPanels::PaintCard`. | V4 is three local edits. |
| Rail icons | `ui/filter_icons.style` names 39 icons from `Resources/icons/folders/`. Upstream also ships the same 39 as 18 px SVG in `folders/svg/` for the folder tabs strip. | V7's set is the 31 filled ones; the other eight, settings shortcuts, are lines already. The 18 px shapes are the same filled files, so they cannot be reused. |

## File structure

New names are proposals; the workstream plan fixes them.

| Path (under `Telegram/`) | Workstream | Responsibility |
| --- | --- | --- |
| `lib_ui/ui/widgets/buttons.cpp`, `lib_ui/ui/widgets/soft_controls.{h,cpp}` | V8 | A button corner hook and a tinted fill for light buttons under soft controls |
| `SourceFiles/window/window_material_fills.{h,cpp}`, `SourceFiles/tests/test_window_material.cpp` | V8 | Tint and readable label colors from the palette, with tests |
| `SourceFiles/intro/intro.style`, `SourceFiles/window/window_lock_widgets.style`, `SourceFiles/chat_helpers/chat_helpers.style`, `lib_ui/ui/layers/box_layer_widget.cpp` and the code that passes those styles in | V8 | Parallel Soft Panels button styles, the box's tinted button, the conversation capsule |
| `SourceFiles/window/window_soft_panels.style`, `SourceFiles/dialogs/dialogs.style`, `SourceFiles/window/window.style` | V2 | The 9 px values |
| `docs/ui-modernization/DESIGN.md` | V2 | The token list |
| `SourceFiles/window/window_soft_panels.{style,cpp}`, `SourceFiles/ui/ui_material_bars.{h,cpp}` | V1 | Elevation styles, the highlight on panel and bar outlines |
| `SourceFiles/history/` composer, date pill and corner button paint sites | V1 | The floating shadow |
| `SourceFiles/history/view/history_view_top_bar_widget.cpp` and its style | V6 | Picture in the header |
| `lib_ui/ui/wrap/slide_wrap.cpp` | V3 | Slide curve hook |
| `SourceFiles/dialogs/dialogs_inner_widget.cpp`, `SourceFiles/dialogs/ui/dialogs_layout.cpp`, `SourceFiles/window/window_filters_menu.cpp` | V3 | Selection glide |
| `SourceFiles/intro/intro_step.cpp`, `SourceFiles/intro/intro.style`, `SourceFiles/history/history_widget.cpp`, `SourceFiles/boxes/about_box.cpp` | V4 | Start step, empty conversation, About box |
| `Resources/icons/folders/`, `SourceFiles/ui/filter_icons.style` | V7 | Outline rail icons, chosen under Soft Panels |
| `SourceFiles/window/window_material*.{h,cpp}`, `SourceFiles/ui/ui_material.{h,cpp}` | V5 | Tinted panel fills, if it goes ahead |
| `docs/ui-modernization/checks/polish-<name>.md` | All | One check record per workstream |

## Workstreams

### 1. V8 Buttons

- **Reference:** [record](polish-references/v8-buttons/README.md),
  [screenshot](polish-references/v8-buttons/buttons.png). Look decided by
  the user: option 2, 10 px.
- **Plan:** [buttons](plans/2026-12-22-polish-buttons.md), written
  2026-12-22: five tasks.
- **Depends on:** nothing left; the user confirmed the reach on 2026-12-22.
- **Produces:** 10 px corners on every `RoundButton` that sets none of its
  own; sign-in and lock buttons 36 px high and as wide as the label, at least
  160 px; a tinted fill on a box's confirming button, at least 72 px wide,
  with a label that passes contrast; the conversation's bottom action as a
  32 px tinted capsule, and so does the News button of a channel.
- **Approach:** a `lib_ui` hook for the corner, read where `RoundButton`
  falls back to `buttonRadius` today, leaving that value alone for the text
  insets. Parallel styles for the sizes. The tint as the label color at 14%
  by day and 20% at night (22% and 28% hovered), with the label raised by
  the app's own contrast code to 4.5:1 on the hovered tint.
- **Tests:** unit tests for the radius rule and for the tint and label over
  the default, night and two unlike test palettes; captures of the four
  places, day and night, at 100% and 200%, beside the sheet; a long-label
  language; keyboard focus on each kind; parity with the layout switch off.
- **Changed while planning:** four places instead of five, and box buttons
  stay 34 px. The plan's
  [differences from the sheet](plans/2026-12-22-polish-buttons.md#differences-from-the-sheet)
  explain both.
- **Not in this workstream:** the filled button's own color. White on the
  default day button is 2.67:1 today, and that is the theme's.
- **Checked:** [record](checks/polish-buttons.md), with the list of buttons
  left for later. The toolkit draws nothing on a button with keyboard focus,
  and buttons take that focus only while a screen reader is active.

### 2. V2 Shape scale

- **Reference:** [record](polish-references/v2-shape-scale/README.md),
  [screenshot](polish-references/v2-shape-scale/shape-scale.png). Decided by
  the user: minimal, with the token list.
- **Plan:** [shape scale](plans/2026-12-23-polish-shape-scale.md), written
  2026-12-23: two tasks.
- **Depends on:** nothing. Runs with or right after V8.
- **Produces:** the three 9 px values at 10, so the build's radii are 8, 10,
  12, 14 and 18 with buttons at 10; the token list of panel D kept as
  `DESIGN.md` in this directory, where later work reads its radii and insets.
- **Tests:** captures of the search field, a conversation bar and the theme
  editor sample before and after; parity with the layout switch off.
- **Not taken:** the full scale. Boxes would go from 8 to 14, which
  reverses a recorded outcome, and menus would move by 2. It would need its
  own plan.

### 3. V1 Depth and edges

- **Reference:** [record](polish-references/v1-depth-edges/README.md),
  [screenshot](polish-references/v1-depth-edges/depth-edges.png).
- **Depends on:** V2, and the user's two choices.
- **Produces:** five named elevation levels (E0 to E4) as style values, day
  and night; a 1 px top highlight on panel and bar outlines; the two-layer
  shadow under the composer, the date pill and the jump button, where it
  replaces the jump button's shadow image.
- **Approach:** `Ui::BoxShadow` with new `BoxShadow` styles; the night values
  are separate because the mockup's 8% is invisible at night. The plan
  decides which widget paints the composer's shadow above the composer.
- **Tests:** captures of each raised element, day and night, on a light and a
  dark wallpaper, at 100% to 200%; scrolling messages under the composer
  shows no shadow left behind; parity with the layout switch off.
- **First task of its plan:** check whether a menu's own shadow is still
  painted when menu transparency gives it the native backdrop. E3 and E4 are
  built only where the app still paints the shadow.

### 4. V6 Header picture

- **Reference:** [record](polish-references/v6-header-heading/README.md),
  [screenshot](polish-references/v6-header-heading/header-heading.png),
  panel A.
- **Depends on:** nothing.
- **Produces:** the chat's 38 px picture in the conversation header in the
  normal layout, 12 px from the edge, with the name and status moved right.
- **Tests:** a private chat, a group, a forum topic, Saved Messages and
  search-in-chat; the narrow one-column layout at the same 38 px; a click on the
  picture does what a click on the bar does today; right-to-left.
- **Not in this workstream:** the chat list heading. A compose button would
  need a new menu, which is a behavior change.

### 5. V3 Motion

- **Reference:** [record](polish-references/v3-motion/README.md),
  [sheet with live cells](polish-references/v3-motion/motion.html),
  [screenshot](polish-references/v3-motion/motion.png).
- **Depends on:** nothing in code. Its `lib_ui` hook waits for V8's to land.
- **Produces:** bars and strips that open on the move curve in the same
  150 ms; the selected fill gliding between chat rows, and the rail's pill
  and marker between folders, in 180 ms; the timing set of panel D as
  constants later work reuses.
- **Tests:** a unit test of the curve against the sheet's values (73% at one
  third, 95% at two thirds); a recorded glide over a short and a long
  distance; the cases under [Review Focus](#review-focus); "Interface
  animations" off.
- **Prototype, separate from the plan:** the menu item fade inside a
  native-backdrop popup. It is built only if the prototype shows no flicker,
  and the result is recorded as go or no-go.

### 6. V4 Branded surfaces

- **Reference:** [record](polish-references/v4-branded-surfaces/README.md),
  [screenshot](polish-references/v4-branded-surfaces/branded-surfaces.png),
  [capture of today](polish-references/v4-branded-surfaces/today-start.jpg).
- **Depends on:** V8, and the user's three choices.
- **Produces:** a start step with the app's mark in place of the plane cover;
  a glyph above the empty conversation's pill; an About box with a centered
  mark, name and version pill. Everyday chrome stays on the theme's accent.
- **Tests:** the start step day and night at 100% to 200%, and the step
  transition into the phone step; the gradient button's label contrast on
  both ends (11.11:1 and 4.95:1 in the sheet); the empty area in one-, two-
  and three-column layouts; the About box's version link and Close button
  still work.
- **Limit:** no test account exists on this machine, so the steps after the
  phone step cannot be run here.

### 7. V7 Rail icons

- **Reference:** [record](polish-references/v7-icons/README.md),
  [screenshot](polish-references/v7-icons/icons.png), panels B and C.
- **Depends on:** artwork. The sheet's drawings are stand-ins.
- **Produces:** outline versions of the 31 filled folder icons the rail can show,
  used under Soft Panels; the filled set stays for everything else.
- **Approach:** SVG files beside the existing ones and a parallel set of
  icon styles. All 31 are drawn for the user's choice.
- **Tests:** every icon in the rail and in the folder editor's icon picker,
  normal and active, day and night, at 100%, 125% and 150%; 3:1 against the
  rail.
- **Not in this workstream:** the rest of the set, about 1,100 icons. Most
  are outlines already.

### 8. V5 Ambient color

- **Reference:** [record](polish-references/v5-ambient-color/README.md),
  [sheet](polish-references/v5-ambient-color/ambient-color.html),
  [screenshot](polish-references/v5-ambient-color/ambient-color.png).
- **Depends on:** V1, and the user's go after the prototype.
- **Produces, in two steps:** first a contrast record computed with the
  build's fill code for the brightness-matched tint, and a prototype behind
  an experimental option; then, on a go, the tint in the panels with a
  setting to turn it off, and optionally the drifting background on lock and
  sign-in.
- **Tests:** unit tests that secondary text stays at 4.5:1 for every tint the
  code can produce; the four test wallpapers, day and night; the lock
  background paused when the window is hidden and still under "Interface
  animations" off.
- **Stop rule:** if the build's own figures fall under 4.5:1, the panels
  tint is dropped and only the lock background remains to decide.

## Verification for every workstream

Each workstream plan ends with a check task and a record in `checks/`. It
uses the [check rows](plans/README.md#check-rows-used-by-element-plans) of
the component plans and adds:

- **Against the sheet:** captures of the changed places beside the sheet's
  panels. A difference is fixed or written down with its reason.
- **Unit tests** for every computed color or curve, run with the existing
  test targets.
- **Contrast** with `tools/Measure-Contrast.ps1` on native captures.
- **The user's look in a real, focused window**, in their everyday theme,
  before the workstream is called done. Captures do not show how Acrylic
  composes, and an unfocused window shows it flat. Send the user the
  reference pictures of how each place should look with the request (asked
  for by the user on 2026-12-23).

## Risks

| Risk | Handling |
| --- | --- |
| The tint lowers label contrast in a theme nobody tested. | Labels are computed per palette and unit-tested; the plain label button remains where a tint cannot pass. |
| Smaller buttons are harder to hit. | 32 px is the smallest height; the conversation strip keeps its whole area. The user judges it in a real window before the sizes spread past the first places. |
| A shadow above the composer is painted by another widget and smears while scrolling. | The V1 plan names the painter and checks scrolling first; "no shadow" stays available. |
| Menus with the native backdrop may not allow content animation or an app-painted shadow. | Prototype and survey before any plan promises them. |
| Upstream redraws or adds folder icons. | Only 31 icons are replaced, and a missing outline falls back to the filled icon. |
| Ambient color costs readability. | Contrast is computed before anything is built, behind a stop rule and an off switch. |
| More `lib_ui` hooks make upstream merges harder. | Three hooks at most (corner, tint, slide curve), each a few lines, each listed in the hooks table. |

## Tracking

| ID | Workstream | Plan | Reference | Tasks done | Status |
| --- | --- | --- | --- | --- | --- |
| V8 | Buttons | [plan](plans/2026-12-22-polish-buttons.md) | [reference](polish-references/v8-buttons/README.md) | 5 / 5 | Done: built, reviewed and [checked](checks/polish-buttons.md); approved by the user on 2026-12-23 |
| V2 | Shape scale | [plan](plans/2026-12-23-polish-shape-scale.md) | [reference](polish-references/v2-shape-scale/README.md) | 2 / 2 | Done: built and [checked](checks/polish-shape-scale.md); approved by the user on 2026-12-23 |
| V1 | Depth and edges | [plan](plans/2026-12-23-polish-depth-edges.md) | [reference](polish-references/v1-depth-edges/README.md) | 4 / 4 | Done: built, reviewed and [checked](checks/polish-depth-edges.md); approved by the user on 2026-12-23 |
| V6 | Header picture | [plan](plans/2026-12-23-polish-header-picture.md) | [reference](polish-references/v6-header-heading/README.md) | 2 / 2 | Done: built, reviewed and [checked](checks/polish-header-picture.md); approved by the user on 2026-12-23 |
| V3 | Motion | [plan](plans/2026-12-23-polish-motion.md) | [try it](polish-references/v3-motion/motion-live.html) | 4 / 4 | Done: built, reviewed and [checked](checks/polish-motion.md); approved by the user on 2026-12-23 |
| V4 | Branded surfaces | [plan](plans/2026-12-23-polish-branded-surfaces.md) | [reference](polish-references/v4-branded-surfaces/README.md) | 4 / 4 | Done: built, reviewed and [checked](checks/polish-branded-surfaces.md); approved by the user on 2026-12-23 |
| V7 | Rail icons | [plan](plans/2026-12-23-polish-rail-icons.md) | [choices](polish-references/v7-icons/choice-weight.png) | 2 / 2 | Done: built with 1A and 2A, reviewed and [checked](checks/polish-rail-icons.md); approved by the user on 2026-12-23 |
| V5 | Ambient color | [plan](plans/2026-12-24-polish-ambient-color.md) | [reference](polish-references/v5-ambient-color/README.md) | 4 / 4 | Built, reviewed and [checked](checks/polish-ambient-color.md); waits for the user's look |
| V8 | Buttons, second round | [plan](plans/2026-12-24-polish-buttons-second.md) | [reference](polish-references/v8-buttons/README.md) | 3 / 4 | Built, reviewed and [checked](checks/polish-buttons-second.md); waits for the user's look |
| - | Newer screens without solid blocks | [plan](plans/2026-12-24-polish-newer-screens.md) | None: the look of the panels beside them | 3 / 3 | Built, reviewed and [checked](checks/polish-newer-screens.md); waits for the user's look |

Update a row when its plan is written and whenever one of its tasks commits.
When the user answers an open decision, move it to "Confirmed by the user"
with the date and record it in the sheet's own record.

## Execution handoff

After a workstream plan is approved, choose how to run it:

1. **Subagent-driven:** a fresh subagent per task, with review between tasks
   (superpowers:subagent-driven-development). Suggested for V8, V1 and V3,
   which touch the toolkit fork.
2. **Inline:** tasks run in one session with checkpoints
   (superpowers:executing-plans). Enough for V2 and V6.

Both skills come from the Superpowers plugin. Where it is not enabled, an
agent reads the skill files from the plugin's folder instead.
