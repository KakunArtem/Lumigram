# Pacing Implementation Plan (A2)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (used for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Give five movements the app already has a better pace: the line under a tab, the jump-to-bottom button, toasts, dialogs and the scroll to a message. No new movement.

**Architecture:** Each change is a curve or a duration at the place where the animation starts, chosen by the Soft Panels layout: `Ui::SoftControls()` in the toolkit and in `SourceFiles/ui`, `Ui::Material::SoftPanels()` elsewhere. The one size, the toast's rise, is an app style value pushed into the toolkit by a hook.

**Tech Stack:** C++20, Qt 6.12 Widgets, `lib_ui` fork branch `soft-panels`, `Ui::Animations::Simple`, a disposable `-testagent` scenario with `Test::RunClockedFrames`.

**Spec:** the [animation plan](../animation-plan.md), workstream A2.

**Visual reference:** group 1 of the [try-it page](../animation-references/README.md#cards).

**Depends on:** [A1](2026-12-24-animation-switch.md) for the toolkit file the hook goes into. It does not ask `Ui::AdvancedMotion()`.

Date: 2026-12-24. Status: done the same day ([record](../checks/animation-pacing.md)); the user asked
for the plans to be built one after another without waiting for approval.
Written against tdesktop `a8a304fac3` plus A1, and `lib_ui` `bfa9dbe4`.

## Decisions this plan builds on

- 2026-12-24, the user, after trying the page: all four groups.
- The animation plan's "plan assumes" entry, still open for the user: pacing
  follows the layout, not the "Advanced animations" switch, as V3's bars do.

## What the user will see

With the Soft Panels layout on and "Interface animations" checked:

| Where | Today | After |
| --- | --- | --- |
| The line under a tab (settings sections, folder tabs, shared media) | Moves at an even pace in 150 ms | Starts fast and settles, 150 ms |
| The round button that appears when a chat is scrolled up | Slides in and out evenly in 150 ms | Starts fast and settles, 150 ms |
| A toast in the middle of the window | Fades in evenly in 200 ms, fades out in 1000 ms | Rises 8 px while fading in on the settling curve in 200 ms; sinks 8 px while fading out in 160 ms |
| A box or a layer over the window | Fades evenly, 200 ms both ways | Fades on the settling curve; closes in 130 ms |
| A jump to a message or to the bottom of a chat | Slow start and slow end, 240 ms | Fast start, soft landing, 240 ms |

With the layout off nothing changes. With animations off nothing moves, as
today.

## Values

| Value | Constant or style name | Where | Card |
| --- | --- | --- | --- |
| `anim::easeOutCubic` | the curve named above | every change | "settling curve" |
| 150 ms | `SettingsSlider`'s `duration`, `historyToDownDuration` | unchanged | Tabs, jump button |
| 200 ms | `Toast::durationFadeIn`, `boxDuration` | unchanged | Toasts, dialogs |
| 160 ms | `kSoftHideDuration` in `lib_ui/ui/toast/toast.cpp` | new | Toasts leave |
| 8 px | `softPanelsToastRise` in `SourceFiles/window/window_soft_panels.style` | new | Toasts rise |
| 130 ms | `kSoftHideDuration` in `lib_ui/ui/layers/layer_widget.cpp` | new | Dialogs close |
| 240 ms | `slideDuration` | unchanged | Scrolling to a message |

## Differences from the animation plan and the cards

- **The jump button gets the curve, not the scale from 0.9.** The roadmap
  left the scale open. The button is a child widget that `CornerButtons`
  moves; scaling it needs the button to know how far it is shown. A3 changes
  the same button for its counter and can add it there.
- **The scroll to a message takes the settling curve for every animated
  jump, in both chat screens.** The roadmap named one line in
  `HistoryWidget`. Chats open in the new chat screen by default
  (`use-modern-chat-view`), whose `ListWidget::scrollTo` already uses its
  computed curve: `sineInOut` when the whole way is animated. The card the
  user tried shows the settling curve for a short jump, so both screens take
  it under the layout, the jump to the bottom included.
- **A toast sinks as it leaves.** The page moves it by the same 8 px both
  ways; the roadmap's line mentions only the rise.
- **Toasts that slide in from an edge are unchanged.** They already move, in
  160 ms.
- **The main menu keeps its 200 ms.** Closing takes 130 ms only when no main
  menu is shown, and only where the layer did not ask for its own duration.
- **Cost is not measured again.** Nothing new is painted: the same frames
  come at other moments, and a dialog's close has fewer of them.

## Global Constraints

- All [ground rules](README.md#ground-rules), the polish plan's
  [global constraints](../polish-plan.md#global-constraints) and the
  animation plan's [added lines](../animation-plan.md#global-constraints).
- **A tab's action still fires 150 ms after the click.** Only the curve
  changes in `DiscreteSlider`.
- **A toast starts to leave at the same moment as today.**
- **Toolkit changes read `Ui::SoftControls()`** and leave upstream unchanged
  when it is unset. The one new setter goes into A1's `soft_motion` file.
- **No new texts and no change to a toolkit style file**, so that the build
  stays small.
- Durations are `constexpr crl::time` in the `.cpp` that uses them.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.
- `lib_ui` is committed in the fork before the app's pin. Nothing is pushed.
  No attribution trailers.

## Review Focus

- **A box closed while it opens, and opened while another closes.** The
  shorter closing time must not leave a cache picture or a dim behind.
- **A toast replaced by another one** while it rises or sinks.
- **A toast in a window whose size changes** while it is shown: the rise is
  part of its geometry.
- **Layers with their own duration** (`layerAnimationDuration`): unchanged.
- **The layout off:** every start call gets exactly the arguments it had.

---

## File structure

| Path (under `Telegram/`) | Change |
| --- | --- |
| `SourceFiles/ui/widgets/discrete_sliders.cpp` | The curve in `DiscreteSlider::setSelectedSection` |
| `SourceFiles/history/view/history_view_corner_buttons.cpp` | The curve in `CornerButtons::updateVisibility` |
| `SourceFiles/history/view/history_view_list_widget.cpp`, `history/history_widget.cpp` | The curve of an animated jump |
| `lib_ui/ui/toast/toast.cpp`, `toast_widget.cpp` | The curve, the leaving time, the rise |
| `lib_ui/ui/layers/layer_widget.cpp` | The curve, the closing time |
| `lib_ui/ui/effects/soft_motion.h`, `.cpp` | `Ui::SetSoftToastRise(int)`, `Ui::SoftToastRise()` |
| `SourceFiles/window/window_soft_panels.style`, `window_soft_panels.cpp` | `softPanelsToastRise` and its push |
| `docs/ui-modernization/DESIGN.md`, `architecture.md`, `checks/animation-pacing.md` | The values, the hook rows, the record |

## Task 1: The checks, failing first

**Files:**
- Create: `.ai\a2\scenario-pacing.cpp`, `.ai\a2\build-scenario.sh`,
  `.ai\a2\run.ps1` (ignored)

- [x] **Step 1: Write the scenario**

A hidden main window at real speed, in two fresh profiles: layout on and
layout off, transparency off. Each movement runs through
`Test::RunClockedFrames` at one third and two thirds of its time, and what is
read is compared with the curve at the frame's two reached bounds.

| Check | Read | Layout on | Layout off |
| --- | --- | --- | --- |
| Tab line | `getCurrentActiveRange().left` of a `SettingsSlider` subclass, at 50 and 100 ms | `easeOutCubic` | linear |
| Toast rising | The toast widget's `y` at 66 and 133 ms | 8 px above its place times `1 - easeOutCubic` | at its place |
| Toast leaving | `y` 80 ms after `hideAnimated`, and whether the widget is gone after 200 ms | half of 8 px down; gone | at its place; still there |
| Box opening | The share of the box's color over the dim beside it, from a grab at 66 and 133 ms | `easeOutCubic` of 200 ms | linear |
| Box closing | The same at 43 and 87 ms, and at 150 ms | `1 - easeOutCubic` of 130 ms; gone | `1 - t / 200`; a quarter left |
| Jump button | The button's `y` at 50 and 100 ms after the chat is scrolled up, in a made-up session | `easeOutCubic` | linear |
| Jump to the bottom | The chat's scroll position at 80 and 160 ms | `easeOutCubic` of 240 ms | `sineInOut` |

The moment a tab's action fires is not a row: it comes from the duration,
which the change does not touch.

- [x] **Step 2: Run it on the code as it is**

Run: `bash .ai/a2/build-scenario.sh before` and
`powershell -File .ai\a2\run.ps1 -Name before -Exe before`
Expected: the layout-off launch passes; the layout-on launch fails every
curve row, because the code is still even-paced.

## Task 2: Tabs, the jump button and the jump to a message

**Files:**
- Modify: `Telegram/SourceFiles/ui/widgets/discrete_sliders.cpp`,
  `history/view/history_view_corner_buttons.cpp`,
  `history/view/history_view_list_widget.cpp`, `history/history_widget.cpp`

- [x] **Step 1: The three curves**

- `DiscreteSlider::setSelectedSection` passes
  `Ui::SoftControls() ? anim::easeOutCubic : anim::linear` to both `start`
  calls.
- `CornerButtons::updateVisibility` passes
  `Ui::Material::SoftPanels() ? anim::easeOutCubic : anim::linear`.
- `ListWidget::scrollTo` takes `anim::easeOutCubic` for
  `AnimatedScroll::Full` too when `Ui::Material::SoftPanels()`.
  `HistoryWidget::animatedScrollToY` passes
  `Ui::Material::SoftPanels() ? anim::easeOutCubic : anim::sineInOut`.

- [x] **Step 2: Commit**

```
git add Telegram/SourceFiles/ui/widgets/discrete_sliders.cpp Telegram/SourceFiles/history
git commit -m "Gave tabs, the jump button and jumps a settling pace."
```

## Task 3: Toasts and dialogs

**Files:**
- Modify: `Telegram/lib_ui/ui/toast/toast.cpp`, `toast_widget.cpp`,
  `lib_ui/ui/layers/layer_widget.cpp`, `lib_ui/ui/effects/soft_motion.h`,
  `.cpp`, `SourceFiles/window/window_soft_panels.style`,
  `window_soft_panels.cpp`

**Interfaces:**
- Produces, in namespace `Ui`: `void SetSoftToastRise(int rise);` and
  `[[nodiscard]] int SoftToastRise();`, 0 until set.

- [x] **Step 1: Toasts**

- `Instance`'s constructor and `hideAnimated` keep their calls for a toast
  attached to an edge. For the others, under `SoftControls()`, showing takes
  `anim::easeOutCubic` and hiding takes `kSoftHideDuration`.
- `Widget::updateGeometry`: for `RectPart::None` the place is `middle` moved
  down by `anim::interpolate(SoftToastRise(), 0, level)`, and
  `Widget::setShownLevel` updates the geometry in that case as well as
  repainting.
- `softPanelsToastRise: 8px;` is pushed by
  `Window::SoftPanels::RefreshSoftControls()`: the value with the layout, 0
  without.

- [x] **Step 2: Dialogs**

In `LayerStackWidget::BackgroundWidget`, under `SoftControls()`:

- `setSpecialLayerShown`, `setLayerShown` and the hiding side of
  `checkWasShown` take `anim::easeOutCubic`;
- `startAnimation` takes `kSoftHideDuration` for `Action::HideLayer`,
  `HideSpecialLayer` and `HideAll` when the caller gave no duration and no
  main menu is shown.

- [x] **Step 3: Build, run the scenario, commit**

Run: `bash .ai/a2/build-scenario.sh after` and
`powershell -File .ai\a2\run.ps1 -Name after -Exe after`
Expected: both launches pass.

```
git -C Telegram/lib_ui add ui/toast ui/layers ui/effects
git -C Telegram/lib_ui -c user.name=... -c user.email=... commit -m "Gave toasts and dialogs a settling pace under soft controls."
git add Telegram/lib_ui Telegram/SourceFiles/window
git commit -m "Gave toasts and dialogs a settling pace."
```

## Task 4: The record

- [x] **Step 1: Write the documents**

- `checks/animation-pacing.md`: the rows above with their results, before and
  after, and what is not verified: the feel, which is the user's to judge
  with the card beside it; real chats; the old chat screen if the scenario
  cannot open it.
- `DESIGN.md`'s Motion table: the new rows. `architecture.md`: the hook rows.
- `animation-plan.md` Tracking and `plans/README.md`: A2's row.

- [x] **Step 2: Commit**

```
git add docs/ui-modernization
git commit -m "Recorded the pacing changes. [skip ci]"
```

## Not in this plan

- Anything that asks `Ui::AdvancedMotion()`.
- The jump button's scale, the dialog's scale (A4), menus.
- A change to any duration that a tab's action waits for.
