# Animation Implementation Plan

> **For agentic workers:** This is a roadmap of separate plans, one per workstream. Write each workstream's plan with superpowers:writing-plans just before it starts, then execute it with superpowers:subagent-driven-development or superpowers:executing-plans. Workstream plans use checkbox (`- [ ]`) steps.

**Goal:** Make the interface move better (pacing, small new movement, three larger transitions) behind one "Advanced animations" switch, without making any frame more expensive than it is today, and answer three open ideas with prototypes.

**Architecture:** Eight workstreams. A measurement comes first and sets the cost limit. A foundation adds the switch, a single "is advanced on" answer and a shared spring. Three build workstreams follow, cheapest first. Three prototypes each end in a recorded go or no-go before anything is planned for them.

**Tech Stack:** C++20, Qt 6.11 Widgets with the Desktop App Toolkit (`lib_ui` fork, branch `soft-panels`), `Ui::Animations`, the `-testagent` harness with its clocked animation helper, the `test_window_material` unit test target.

**Spec:** the [animation research](research-animation.md) and the [try-it page](animation-references/README.md), whose 16 cards are the candidates.

Date: 2026-12-24. Status: every workstream was built and checked the same
day, see [Tracking](#tracking); nothing is pushed, and the look and feel
wait for the user. The user chose what to plan (see
[Decisions](#decisions)). The order, the technical approaches and
every "plan assumes" entry are this plan's proposals. The earlier
[architecture](architecture.md) and [polish plan](polish-plan.md) stay in
force; this plan adds to them.

---

## Scope check

The candidates touch independent parts of the interface, so the work is split
into one plan per workstream, written just before the workstream starts. Plans
go in `plans/` as `YYYY-MM-DD-animation-<name>.md` and are added to the
[plans index](plans/README.md#animation-plans).

| Order | ID | Workstream | Size | Starts when |
| --- | --- | --- | --- | --- |
| 1 | A0 | Baseline measurement | Small: a Release build and a record, no product code | Now |
| 2 | A1 | Switch and shared helpers | Medium: a setting, a Windows setting read, a spring, one toolkit file | Now; does not wait for A0 |
| 3 | A2 | Pacing | Small: five places, curves and two durations | After A1 |
| 4 | A3 | Small new movement | Medium: five candidates on small areas | After A1 and A0 |
| 5 | A4 | Larger transitions | Medium to large: three candidates, each measured | After A3 |
| 6 | P1 | Prototype: menu items | Small prototype | After A1 |
| 7 | P2 | Prototype: photo into the viewer | Medium prototype | After A1 |
| 8 | P3 | Prototype: wheel scrolling | Medium prototype | After A1 |

Reasons for the order:

- A0 is first because every later check compares against it, and it answers
  whether the animation timer needs work at all.
- A1 comes before any movement: everything new asks it whether it may run.
- A2 costs no extra frames, so it carries the least risk and shows a result
  early.
- A3 before A4: the small candidates prove the spring and the switch before
  the candidates that repaint large areas.
- The prototypes need only A1. They can run between the build workstreams,
  one at a time, since two of them touch the toolkit.

## References

| What | Where |
| --- | --- |
| Findings, sources and the performance rules | [Animation research](research-animation.md) |
| The candidates in motion, today beside new | [Try-it page](animation-references/animation-live.html), its [record](animation-references/README.md) and [still picture](animation-references/animation-live.png) |
| The motion already built | [V3 plan](plans/2026-12-23-polish-motion.md) and [checks](checks/polish-motion.md) |
| Why menus with transparency are instant | [Popup Acrylic record](decisions/popup-acrylic.md) |
| Rules for pictures taken of widgets | [Grab audit](checks/grab-audit.md), [grabs contract](architecture.md#grabs-c5) |
| Toolkit hooks and settings so far | [Hooks](architecture.md#toolkit-fork-hooks), [settings and switches](architecture.md#settings-and-switches) |
| Harness helpers | `Telegram/SourceFiles/test/README.md`, `test/docs/helpers/test_animation_clock.md`, "Release builds with the harness" in `test/docs/launch.md` |

Each workstream plan copies its durations and distances from the card of the
try-it page it builds, and says where it departs from the card.

## Decisions

### Confirmed by the user

- 2026-12-24: investigate animation improvements, with a toggle that turns
  advanced animations on or off, and performance considered first.
- 2026-12-24, after trying the page: all four groups, and plan everything,
  with prototypes for the menu, the media viewer and wheel scrolling.
- Still in force from 2026-12-23: the selection glide at 180 ms and bars that
  settle in 150 ms.

### Open, with what this plan assumes

Each decision is the user's. The middle column is a proposal, so that the
plans can be written; a different answer changes the named workstream only.

| Decision | Plan assumes | Needed before |
| --- | --- | --- |
| Is "Advanced animations" on at first? | On | A1 |
| Does it survive signing out of the last account? | Yes, like the layout switch | A1 |
| Where is the switch? | In the "Battery and Animations" box, under "Interface animations" | A1 |
| Does it need the Soft Panels layout? | Yes: with the layout off the app stays exactly upstream, and the switch is not shown | A1 |
| Windows' "Animation effects" off | Turns Advanced off; today's animations stay under the app's own switch | A1 |
| Do the pacing changes follow the switch or the layout? | The layout, as V3's bars do | A2 |
| Bounce | None: the spring never overshoots | A1 |
| Press feedback on buttons that already ripple | No second signal: the scale goes only where no ripple shows | A3 |
| The budget for one animated frame | 4 ms of painting in a Release build at 100%, until A0 gives a measured figure. A0 could only measure a Debug build; until a Release run, new movement is held to "no dearer than today's frame of a like area in the same Debug build" ([baseline](checks/animation-baseline.md#what-the-next-workstreams-use)) | A3 |
| May the Release dependencies be rebuilt, so that cost can be measured in Release? | Not rebuilt: the root guide keeps that for the user's request. Cost is compared before and after in Debug | Any cost claim in Release |
| Each prototype's go or no-go | Decided by the user from the prototype's record | After each prototype |

## Global Constraints

The [ground rules](plans/README.md#ground-rules) of the component plans and
the polish plan's [global constraints](polish-plan.md#global-constraints)
apply to every workstream plan. These lines are added to them:

- **Three levels.** Off: nothing moves. Standard: exactly today's motion.
  Advanced: Standard plus this plan's new movement. With the switch off, and
  with the layout off, captures and timings equal those taken before the
  workstream.
- **One question.** New movement asks one function whether Advanced is on.
  Nothing reads the preference, the battery state or the Windows setting
  directly.
- **The ten [performance rules](research-animation.md#performance-rules)**
  hold for every candidate. A candidate that breaks one is changed or dropped,
  and the record says which.
- **Cost is measured, not judged.** Each new movement is measured before and
  after in a Release build without link-time optimization, against A0's
  figures. Release is built only to measure, as the root guide allows; this is
  the one exception to "never build Release" in the ground rules. A Debug
  build still proves the change compiles, and the harness option is switched
  back off afterwards.
- **No instrumentation in product code.** Measuring uses the harness and a
  disposable overlay.
- **`universalDuration` does not change.** The engine's tick is derived from
  it.
- **Durations of 400 ms or less started through `Ui::Animations::Simple`
  pause network processing.** That is wanted for short one-off animations.
  Springs and anything that can run longer use `Ui::Animations::Basic`.
- **The state changes first.** No action, callback or network request waits
  for a new animation.
- **Whole pixels at rest and for text.** A spring gives fractional positions;
  anything with text is drawn at whole device pixels.
- **A change of level finishes running animations at once**, the way
  `anim::Disables()` is handled today.
- **The setting is a named preference**, never a field in the settings stream
  and never a `PowerSaving` flag.
- **Toolkit changes are hooks** that leave upstream unchanged when unset, each
  with a row in the architecture's
  [hooks table](architecture.md#toolkit-fork-hooks). New toolkit logic goes in
  a new file.

## Review Focus

Conditions the try-it page does not show and that are most likely to go wrong:

- **Interrupted in the middle.** A second click, a scroll, a list that changes
  under the movement, a dialog closed while it opens. Each must end in the
  right place with nothing left behind.
- **Minimized or hidden while moving.** The translucent main window once kept
  a stale frame after a restore; an animation that ends while the window is
  minimized must leave the final state painted.
- **Transparency on and off.** With the window material on, the chat list
  paints rows without its scroll cache, so the same movement costs more there.
- **Scale.** 100% to 200%: a 24 px move, a scale to 0.97 and a spring's last
  pixel each look different at 150%.
- **A slow first frame.** Opening a chat or a dialog blocks the app for a
  moment. V3 solved this for the glide by limiting how far one late frame
  moves it; every new movement needs the same.
- **Remote sessions and battery.** Windows reports animations off in a remote
  session, and battery saver turns everything off. Both can flip while the app
  runs.
- **Tabs wait for their underline.** A tab's action fires when its underline
  stops. Any longer duration there makes tabs slower.

---

## Verified codebase facts

Read on 2026-12-24 at tdesktop `9eb14c0e8c` and `lib_ui` `2abcc7fd`. Paths are
relative to `Telegram/`. Nothing was built or run; a workstream plan rechecks
the names it uses.

| Area | Fact | Consequence |
| --- | --- | --- |
| Preferences | `Core::Settings::readPref` and `writePref` (`core/core_settings.h`) store named values; a preference has no change stream of its own. `window_material_chat_background` keeps a file-level `rpl::variable` beside its setter for that. | The switch follows that pattern: a key, a getter, a setter and one stream. |
| Signing out | `kKeptOnLastLogout` in `core/core_settings.cpp` lists six keys that survive `resetOnLastLogout`. `window_ambient_color` is not among them. | Surviving needs a seventh entry. |
| Off state | `anim::Disabled()`, `SetDisabled()` and `Disables()` (`lib_ui/ui/effects/animation_value.*`) hold one `rpl::variable<bool>`. `PowerSaving::Set` and `SetForceAll` (`ui/power_saving.cpp`) write it. Battery saver reaches it through `SetForceAll`. | Advanced only has to follow `anim::Disables()` to cover both the app's switch and battery saver. |
| Settings box | `Settings::PowerSavingBox` (`settings/settings_power_saving.cpp`) builds the checkboxes and then adds one switch row, "Save Power on Low Battery". It saves everything on Save. | The new switch is a second row of the same kind. |
| Windows setting | Nothing reads `SPI_GETCLIENTAREAANIMATION`. `HighContrastEnabled()` in `platform/win/window_material_win.cpp` already calls `SystemParametersInfo`. `WindowsIntegration::processEvent` (`platform/win/integration_win.cpp`) handles `WM_SETTINGCHANGE` for every window. | Read at start, read again in that handler, ignore an unchanged value. |
| Fork hooks | `lib_ui/ui/widgets/soft_controls.h` holds the fork's switches; none concerns motion. | The motion switch and the spring get their own toolkit file. |
| Spring precedent | `ElasticScroll::overscrollSpringStart` and `overscrollSpringUpdate` run a critically damped spring from the scroll speed. `Ui::SelectionGlide` (`ui/ui_selection_glide.*`) can be redirected and limits a late frame to 20 ms. | The shared spring combines the two. |
| Tabs | `DiscreteSlider::setSelectedSection` (`ui/widgets/discrete_sliders.cpp`) animates on the default linear curve and fires the tab's action only after the animation's time. `SettingsSlider` gives 150 ms. Folder tabs (`ChatsFiltersTabs`) derive from it. | Only the curve changes; the duration stays. |
| Jump button | `CornerButtons::updateVisibility` starts a linear 150 ms animation; `updatePositions` slides the buttons. `HistoryWidget` uses the same class. | One place for the curve. |
| Toasts | `Ui::Toast::Instance` (`lib_ui/ui/toast/toast.cpp`) fades in over `durationFadeIn` (200) and out over `durationFadeOut` (1000), linear; opacity is applied in `Widget::paintEvent`. | Curve, leaving time and the rise are toolkit changes behind a hook. |
| Dialogs | `LayerStackWidget::BackgroundWidget` (`lib_ui/ui/layers/layer_widget.cpp`) fades the layer linearly over `boxDuration` (200) both ways. | Curve and closing time are toolkit changes behind a hook. |
| Scroll to a message | `HistoryWidget::animatedScrollToY` computes a curve and then passes `anim::sineInOut`. `HistoryView::ListWidget::scrollTo` already uses its computed curve. | A one-line change in the main chat screen. Topics, comments and scheduled messages already behave as the card shows. |
| Reply strip | The main chat screen (`HistoryWidget`) paints its strip directly in `drawField` and takes a fixed height from the chat area. In topics, comments and scheduled messages, `ComposeControls`' `FieldHeader` is a child widget shown and hidden at once. | Two implementations; the main chat is the one seen most and the harder one. |
| Badges | `Ui::PaintUnreadBadge` is a stateless paint call. `JumpDownButton::setUnreadCount` stores a count and repaints. | The jump button's counter is easy. A chat row has nowhere to keep "appeared just now". |
| Press | `RippleButton::onStateChanged` adds a ripple on press. `RoundButton::paintEvent` switches its fill at once. Nothing scales. | The scale is a toolkit change in the button's own paint. |
| Chats changing places | `InnerWidget::handleChatListEntryRefreshes` receives the old and new position and the row's height, and repaints. `Dialogs::Widget` also jumps the scroll when a move crosses the visible top. Pinned reorder already paints rows with a vertical offset. The scroll cache is off while the window material is on. | The movement has its inputs and a painting precedent, and no cached rows where it matters. |
| Screen change | `Window::SlideAnimation` (`window/window_slide_animation.cpp`) moves the new picture across the full width with rising opacity and the old one by `slideShift`, over `slideDuration` (240) on `easeOutCirc`. | The new transition is a second way to paint the same two pictures. |
| Menus | `PopupMenu::startShowAnimation` returns early with the native backdrop. The menu's content is a child widget inside a scroll area and can be turned into a picture. `grabForPanelAnimation` fills the menu's color behind it. | An item fade needs a picture of the content alone. |
| Media viewer | `OverlayWidget` shows its window with no transition. The window is translucent. `contentGeometry()` already animates the picture's rectangle, but only on the graphics-card renderers. `OpenRequest` (`media/view/media_view_open_common.h`) carries no rectangle. | The prototype adds the rectangle and a fade of the background; the software renderer stays instant. |
| Wheel | Chats and the chat list use `Ui::ElasticScroll`. `handleWheelEvent` moves the content at once for wheel notches. A Windows precision touchpad may arrive the same way with small steps (not confirmed). `kinetic-scroller` is off on Windows and ignores mouse wheels. | The notch branch is the hook; touchpads must stay direct. |
| Tests | `Test::RunClockedFrames` (`test/test_animation_clock.h`) runs an action and renders frames at chosen times. `test_window_material` is a standalone test program built when `TDESKTOP_BUILD_MATERIAL_TESTS` is on, which it is in `out/`. | Movement is checked at fixed times; the spring's arithmetic gets unit tests. |
| Build tree | `out/CMakeCache.txt` lists only the Debug configuration and `TDESKTOP_RELEASE_TEST_HARNESS` off. | A0 starts by configuring a Release build with the harness. |

## File structure

New names are proposals; the workstream plan fixes them.

| Path (under `Telegram/`) | Workstream | Responsibility |
| --- | --- | --- |
| `lib_ui/ui/effects/soft_motion.{h,cpp}` (new) | A1 | The toolkit's copy of "Advanced is on", with a change stream, and the shared spring |
| `SourceFiles/window/window_motion.{h,cpp}` (new) | A1 | The preference, the one function that combines it with the layout, the off state and the Windows setting, and the push into the toolkit |
| `SourceFiles/platform/win/` beside `HighContrastEnabled()`, `integration_win.cpp` | A1 | Reading Windows' "Animation effects" and reading it again on a settings change |
| `SourceFiles/settings/settings_power_saving.cpp`, `Resources/langs/lang.strings`, `core/core_settings.cpp` | A1 | The switch row, its texts, the kept key |
| `SourceFiles/tests/test_window_material.cpp`, `cmake/test_window_material.cmake` | A1 | Unit tests of the spring and of the level function |
| `docs/ui-modernization/DESIGN.md` | A1 | A motion section: the durations, curves and spring values in use |
| `SourceFiles/ui/widgets/discrete_sliders.cpp`, `history/view/history_view_corner_buttons.cpp`, `history/history_widget.cpp`, `lib_ui/ui/toast/`, `lib_ui/ui/layers/layer_widget.cpp` | A2 | Pacing |
| `SourceFiles/ui/ui_selection_glide.*`, `lib_ui/ui/widgets/buttons.cpp`, `SourceFiles/ui/controls/jump_down_button.cpp`, `history/history_widget.cpp`, `history/view/controls/history_view_compose_controls.cpp` | A3 | Spring glide, press, counter, reply strip |
| `lib_ui/ui/layers/layer_widget.cpp`, `SourceFiles/dialogs/dialogs_inner_widget.*`, `window/window_slide_animation.*` | A4 | Dialog scale, chats changing places, screen change |
| `lib_ui/ui/widgets/popup_menu.cpp`; `SourceFiles/media/view/`; `lib_ui/ui/widgets/elastic_scroll.cpp` | P1; P2; P3 | The three prototypes, each behind an experimental option |
| `docs/ui-modernization/checks/animation-<name>.md`, `decisions/<prototype>.md` | All | One check record per workstream, one decision record per prototype |

## Workstreams

### A0 Baseline measurement

- **Produces:** a record, `checks/animation-baseline.md`, with the painting
  time and the frame spacing of today's main transitions on the user's
  display: opening a dialog, a screen change, a sliding bar, the selection
  glide, a tab change, scrolling the chat list and a chat. No product code.
- **Approach:** configure a Release build without link-time optimization and
  with the harness, as the launch guide describes. A disposable scenario runs
  each transition in the real window at real speed and logs when each frame
  was painted and how long its paint took. Transparency on and off, 100% and
  the user's own scale.
- **Answers:** the budget for one animated frame, in place of the provisional
  4 ms; and whether frames arrive evenly on this display with the engine's
  8 ms timer. Uneven frames become a recorded finding and a separate decision,
  since changing the timer touches every animation in the app.
- **Needs from the user:** the display's refresh rate, and the app closed
  while the Release build runs.
- **Limit:** made-up chats, offline, as in the earlier checks. Real chats with
  media cost more.

### A1 Switch and shared helpers

- **Produces:**
  - the preference and its switch row, "Advanced animations", in the "Battery
    and Animations" box, shown with the Soft Panels layout;
  - one function that says whether Advanced is on: the preference, the
    layout, the app's off state (which already includes battery saver) and
    Windows' "Animation effects";
  - the same answer inside the toolkit, with a change stream;
  - a shared spring: no bounce, keeps its speed when given a new target,
    limits a late frame, runs on `Ui::Animations::Basic`, ends exactly on its
    target;
  - a motion section in `DESIGN.md`.
- **Approach:** the preference follows `window_material_chat_background`. The
  Windows setting is read at start and again on `WM_SETTINGCHANGE`. The spring
  takes its arithmetic from `ElasticScroll`'s and its late-frame limit from
  `Ui::SelectionGlide`.
- **Tests:** unit tests that the spring reaches its target without passing
  it, keeps its speed across a new target, and ends in a bounded time; a
  truth table for the level function; the switch saved, restored after a
  restart and after signing out; Windows' setting flipped while the app runs;
  battery saver forced on. Nothing in the app moves differently yet, so
  captures with the switch on and off are equal.
- **Not in this workstream:** any movement.

### A2 Pacing

- **Reference:** group 1 of the try-it page.
- **Produces:** the settling curve at the same duration for tab underlines
  and the jump-to-bottom button; toasts that rise in and leave in 160 ms;
  dialogs that fade on the settling curve and close in 130 ms; the computed
  curve used when the main chat screen scrolls to a message.
- **Approach:** each is chosen by the Soft Panels layout, in the toolkit
  through the existing `SoftControls()` switch. Sizes such as the toast's rise
  are style values.
- **Tests:** clocked frames one third into each movement against the curve,
  as V3 did for bars; a tab's action still fires at 150 ms; a toast's total
  time on screen is unchanged apart from its leaving; parity with the layout
  off.
- **Open inside it:** the button's small scale is built only if the button's
  own paint can do it; otherwise the curve alone.

### A3 Small new movement

- **Reference:** group 2 of the try-it page. Everything here follows the
  switch.
- **Produces, one candidate per task, each measured:**
  - the selection glide on the spring, for chats and folders;
  - the glide for other selected pills. Its first step lists the pills that
    jump today;
  - press feedback: a scale to 0.97 in the button's own paint, where no
    ripple already answers;
  - the jump button's counter appearing with a short scale and fade;
  - the reply strip sliding open, in the main chat and in topics, comments
    and scheduled messages.
- **Tests:** the redirect case of the try-it page at fixed times, compared
  with the spring's arithmetic; each movement interrupted; the switch off
  gives today's frames exactly; cost against A0's budget.
- **Known limits, to settle in its plan:**
  - Unread badges in the chat list have no place to remember that they just
    appeared. They are built only if a row can carry that cheaply; otherwise
    dropped, with the reason recorded.
  - The reply strip changes the height of the chat area on every frame. If
    that costs more than the budget, the chat area takes its final size at
    once and only the strip moves.
  - The main chat screen paints its strip directly, so there the strip's
    height becomes an animated value in its layout; the other screens animate
    a child widget. They are two tasks.

### A4 Larger transitions

- **Reference:** group 3 of the try-it page. Everything here follows the
  switch, and each candidate is its own task with its own measurement and its
  own yes or no.
- **Produces:**
  - dialogs that also grow from 96% while fading in;
  - a chat that moves to its new place in the list in 200 ms;
  - a screen change with a short move and a fade in place of the full slide.
- **Approach:**
  - The dialog scales the picture of itself it already has.
  - The chat list reuses the vertical offset that pinned reorder paints with.
    It moves only while both places are in view, not while scrolling, one
    move at a time, and not when the list jumps its scroll for the move.
  - The screen change is a second way to paint the two pictures
    `Window::SlideAnimation` already holds.
- **Stop rule:** a candidate whose animated frame costs more than today's
  frame of the same transition is dropped or simplified. The screen change
  must come out cheaper than the slide it replaces.
- **Tests:** the cases under [Review Focus](#review-focus); transparency on
  and off; a burst of new messages; a dialog opened over a playing video.

### P1 Prototype: menu items over a frosted menu

- **Question:** can a menu's content fade in over the native backdrop without
  flicker, an empty first frame or a visible delay? And does a 120 ms fade
  still feel instant on a menu opened many times a day?
- **Prototype:** behind an experimental option. The window appears at once;
  a picture of the content alone fades in and rises 6 px. Menus opened from
  the keyboard stay instant.
- **Record:** `decisions/menu-item-fade.md`, go or no-go, with frames.
- **Default if unclear:** no-go. Menus stay instant, as decided on 2026-12-23.

### P2 Prototype: a photo growing into the viewer

- **Question:** can the viewer start from the picture's place in the chat and
  return there, without a late first frame and on every renderer?
- **Prototype:** behind an experimental option, photos in messages only. The
  click site passes the picture's rectangle on the screen; the viewer reuses
  its rectangle animation and fades its background. Closing returns to the
  message if it is still in view, and fades otherwise.
- **Known limits:** the rectangle animation exists only on the graphics-card
  renderers, so the software renderer stays instant. The background has no
  opacity control yet. Showing a full-screen window takes time of its own,
  which may eat the first frames.
- **Record:** `decisions/viewer-open.md`.

### P3 Prototype: smooth mouse wheel scrolling

- **Question:** does wheel scrolling on the shared spring feel better without
  feeling late, and can the chat repaint on every frame within the budget?
- **Prototype:** behind an experimental option, in the wheel-notch branch of
  `ElasticScroll`, for the chat list and chats. Touchpads, which send their
  own fine steps, stay direct; telling the two apart on Windows is part of
  the question.
- **Measured:** frame cost while a chat with media scrolls; the delay from
  the wheel to the first movement.
- **Record:** `decisions/wheel-scrolling.md`.
- **Default if unclear:** no-go. It changes how the most frequent action in
  the app feels.

## Verification for every workstream

Each workstream plan ends with a check task and a record in `checks/`. It
uses the [check rows](plans/README.md#check-rows-used-by-element-plans) and
the polish plan's
[verification](polish-plan.md#verification-for-every-workstream), and adds:

- **At fixed times.** `Test::RunClockedFrames` renders each movement at
  chosen moments, and the frame is compared with the curve or the spring's
  arithmetic.
- **Unit tests** for every computed value, in `test_window_material`.
- **Cost** in a Release build, before and after, against A0.
- **Three levels.** Off, Standard and Advanced each captured; Standard equals
  the capture from before the workstream.
- **The user's look in the real window,** with the card of the try-it page
  sent beside the request, as asked on 2026-12-23. Movement is judged by
  hand; a frame at a fixed time does not show how it feels.

## Risks

| Risk | Handling |
| --- | --- |
| A movement looks right on the page and costs too much in the app. | Measured against A0 before it is called done; a stop rule per candidate. |
| The engine's timer makes smooth movement uneven on a fast display. | A0 measures it first. A change to the timer is its own decision, not part of these workstreams. |
| More toolkit hooks make upstream merges harder. | New logic in one new toolkit file; changes to existing files are a few lines each and listed in the hooks table. |
| A new movement fights an existing one, such as the scroll jump when a chat moves. | The workstream plan names every existing animation and jump in the place it changes, from the facts table. |
| A spring leaves text half a pixel off. | Whole device pixels for text and at rest, checked at 125% and 150%. |
| Upstream changes the code a prototype hooks into. | Prototypes stay behind experimental options and are small; a no-go removes them. |
| The made-up chats of the checks are lighter than real ones. | The user's look in their own chats is part of every workstream; the limit is written in each record. |

## Tracking

| ID | Workstream | Plan | Reference | Tasks done | Status |
| --- | --- | --- | --- | --- | --- |
| A0 | Baseline measurement | [plan](plans/2026-12-24-animation-baseline.md) | [Performance rules](research-animation.md#performance-rules) | 3 / 4 | Measured in a Debug build on 2026-12-24 ([record](checks/animation-baseline.md)). Blocked on the user for the rest: a Release build cannot link until the Release dependencies are built, so the budget stays the provisional 4 ms and the timer question stays open |
| A1 | Switch and shared helpers | [plan](plans/2026-12-24-animation-switch.md) | [The toggle](research-animation.md#the-toggle) | 3 / 3 | Built and checked on 2026-12-24 ([record](checks/animation-switch.md)). The look waits for the user |
| A2 | Pacing | [plan](plans/2026-12-24-animation-pacing.md) | [Group 1](animation-references/README.md#cards) | 4 / 4 | Built and checked on 2026-12-24 ([record](checks/animation-pacing.md)). The feel waits for the user |
| A3 | Small new movement | [plan](plans/2026-12-24-animation-small.md) | [Group 2](animation-references/README.md#cards) | 5 / 5 | Built and checked on 2026-12-24 ([record](checks/animation-small.md)). Unread badges in the chat list and the other kinds of pill were left out, with reasons in the plan. The look waits for the user |
| A4 | Larger transitions | [plan](plans/2026-12-24-animation-larger.md) | [Group 3](animation-references/README.md#cards) | 4 / 4 | Built, checked and reviewed on 2026-12-24 ([record](checks/animation-larger.md)). The dialog scale and the chat move stayed; the screen change stayed only for a translucent chat surface, by the cost. The look waits for the user |
| P1 | Prototype: menu items | [plan](plans/2026-12-24-animation-menu-fade.md) | [Group 4](animation-references/README.md#cards) | 2 / 2 | Built and checked on 2026-12-24 ([record](decisions/menu-item-fade.md)): it works and costs nothing; no-go by default until the user has tried it behind the experimental option "Fade menu items in" |
| P2 | Prototype: photo into the viewer | [plan](plans/2026-12-24-animation-viewer-open.md) | [Group 4](animation-references/README.md#cards) | 2 / 2 | Built and checked on 2026-12-24 ([record](decisions/viewer-open.md)): the first frame is not late and the animation runs at the display's rate on QRhi; proposed go after the user has tried it behind the experimental option "Open photos from their place" |
| P3 | Prototype: wheel scrolling | [plan](plans/2026-12-24-animation-wheel-scroll.md) | [Group 4](animation-references/README.md#cards) | 2 / 2 | Built and checked on 2026-12-24 ([record](decisions/wheel-scrolling.md)): the glide is exact, but a chat repaint does not fit a 120 Hz frame in a Debug build and the first movement is later and smaller; no-go by the roadmap's rule, behind the experimental option "Smooth mouse wheel scrolling" |

Update a row when its plan is written and whenever one of its tasks commits.
When the user answers an open decision, move it to "Confirmed by the user"
with the date.

## Execution handoff

After a workstream plan is approved, choose how to run it:

1. **Subagent-driven:** a fresh subagent per task, with review between tasks
   (superpowers:subagent-driven-development). Suggested for A1, A3 and A4,
   which touch the toolkit fork.
2. **Inline:** tasks run in one session with checkpoints
   (superpowers:executing-plans). Enough for A0, A2 and the prototypes.

Both skills come from the Superpowers plugin. Where it is not enabled, an
agent reads the skill files from the plugin's folder instead.
