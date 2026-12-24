# Small New Movement Implementation Plan (A3)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (used for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add the five small movements of group 2 that can be built cheaply: the highlight on a spring, a glide for one more kind of pill, press feedback where no ripple answers, the jump button's counter appearing, and the reply strip sliding open.

**Architecture:** Every movement asks `Ui::AdvancedMotion()` at the moment it would start and shows its end state at once when the answer is no. The spring is A1's `Ui::SpringValue`; the short one-off movements are `Ui::Animations::Simple`. No new toolkit hook is needed: the toolkit code asks the question A1 added.

**Tech Stack:** C++20, Qt 6.12 Widgets, `lib_ui` fork branch `soft-panels`, the unit test `test_window_material`, a disposable `-testagent` scenario with `Test::RunClockedFrames`.

**Spec:** the [animation plan](../animation-plan.md), workstream A3.

**Visual reference:** group 2 of the [try-it page](../animation-references/README.md#cards).

**Depends on:** [A1](2026-12-24-animation-switch.md) and [A2](2026-12-24-animation-pacing.md).

Date: 2026-12-24. Status: done the same day ([record](../checks/animation-small.md)); the user asked
for the plans to be built one after another without waiting for approval.

## What the user will see

With "Advanced animations" on (the layout on, animations on, Windows'
animation effects on):

| Where | Standard, as today | Advanced |
| --- | --- | --- |
| The highlight of the open chat and of the selected folder | Glides in 180 ms; a second click in the middle starts it again from rest | Moves on a spring: a second click turns it without losing its speed |
| The selected pill in a row of small tabs (gift lists, profile gifts, stories, color tabs) | Jumps | Glides on the same spring |
| The wide pill buttons at the bottom of a chat (Join, Unmute, Unblock, the pinned section's button) | The tint changes under the pointer and on a press | The same, and the pill shrinks to 97% in 120 ms while pressed |
| The counter on the round jump button | Appears at once | Grows from 80% while fading in, 150 ms |
| The strip above the message field (reply, edit, forward, link) | Appears and leaves at once; the chat jumps by its height | Slides open and closed in 150 ms on the settling curve |

With the switch off, or the layout off, all of these are exactly as today.

## Values

| Value | Constant | File | Card |
| --- | --- | --- | --- |
| 28 radians a second | `Ui::kSpringResponse` | `lib_ui/ui/effects/soft_motion.h` | Spring |
| 0.5 px | `kSpringPrecision` | `SourceFiles/ui/ui_selection_glide.cpp` | Spring |
| 1000 ms | `kSpringMaxDuration` | the same file | Spring |
| 0.97, 120 ms | `kPressScale`, `kPressDuration` | `lib_ui/ui/widgets/buttons.cpp` | Press feedback |
| 0.8, 150 ms | `kBadgeScale`, `kBadgeDuration` | `SourceFiles/ui/controls/jump_down_button.cpp` | Badges |
| 150 ms, `anim::easeOutCubic` | `kHeaderSlideDuration` | `SourceFiles/history/view/controls/history_view_compose_controls.cpp` | Reply strip |

## Decided while planning

Each line is a choice the roadmap left to this plan.

- **Which pills glide.** A survey of the code found these selected pills that
  jump today: `Ui::SubTabs`, the gift box's own tabs, `Ui::LabeledEmojiTabs`,
  the tabs of the reactions list and the rows of the theme editor. Only
  `Ui::SubTabs` is built: one widget paints all of its tabs, so the pill can
  be painted between them. In the others every tab is its own widget or its
  own cached picture; a pill between them needs a new painting layer in
  their parent, which is a redesign of each, not a small movement. Hover
  highlights (menus, autocomplete, lists) are not selections and stay as
  they are.
- **Press feedback scales the pill, not the label.** The rule is whole
  pixels for text; a button held down would show blurred text. Only the
  pill buttons qualify: every other button answers with a ripple.
- **Unread badges in the chat list are dropped.** A row is painted from the
  chat's state each time and remembers nothing between paints. Remembering
  when a badge appeared needs a time per chat and a repaint timer over the
  list, exactly at the moment many chats change at once. The counter of the
  jump button is one widget and gets the movement.
- **The reply strip is built in `HistoryView::ComposeControls` only.** The
  roadmap took `HistoryWidget` for the main chat. Chats open in the newer
  chat screen (`use-modern-chat-view`, on by default), which uses
  `ComposeControls`, as do topics, comments and scheduled messages. The old
  screen keeps its instant strip.
- **A leaving strip closes empty.** Its content is gone the moment the reply
  is cancelled; the composer's surface closes over 150 ms.
- **A change of level** lands the spring at its next tick. The three short
  movements (120 to 150 ms) run to their end.

## Global Constraints

- All [ground rules](README.md#ground-rules), the polish plan's
  [global constraints](../polish-plan.md#global-constraints) and the
  animation plan's [added lines](../animation-plan.md#global-constraints).
- **Cost in Debug.** A Release build is not possible yet
  ([baseline](../checks/animation-baseline.md#what-is-missing)). Each
  movement's frame is compared with the same build's frame of a like area,
  and the record says so.
- **The state changes first.** The chat opens, the tab's action fires and the
  reply is set before anything moves.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.
- `lib_ui` is committed in the fork before the app's pin. Nothing is pushed.
  No attribution trailers.

## Review Focus

- **The highlight turned twice in the middle**, and turned back to where it
  came from.
- **A glide whose target moves**: a message reorders the list, the list
  scrolls, the tabs scroll.
- **The strip opened and cancelled at once**, and a reply replaced by an
  edit while it opens.
- **The chat kept at its bottom** while the strip opens, and kept in place
  when it is scrolled up.
- **Standard and layout off:** the same frames as before this plan.

---

## File structure

| Path (under `Telegram/`) | Change |
| --- | --- |
| `SourceFiles/ui/ui_selection_glide.h`, `.cpp` | The spring mode |
| `SourceFiles/dialogs/dialogs_inner_widget.cpp`, `window/window_filters_menu.cpp` | Pass the target to `start` |
| `SourceFiles/ui/controls/sub_tabs.h`, `.cpp` | The pill's glide |
| `lib_ui/ui/widgets/buttons.h`, `.cpp` | `FlatButton`'s press scale |
| `SourceFiles/ui/controls/jump_down_button.h`, `.cpp` | The counter's appearance |
| `SourceFiles/history/view/controls/history_view_compose_controls.h`, `.cpp` | The strip's height |
| `SourceFiles/tests/test_window_material.cpp` | The spring glide's arithmetic |

## Task 1: The highlight on the spring

**Files:**
- Modify: `Telegram/SourceFiles/ui/ui_selection_glide.h`, `.cpp`,
  `dialogs/dialogs_inner_widget.cpp`, `window/window_filters_menu.cpp`,
  `tests/test_window_material.cpp`

**Interfaces:**
- Changes: `void SelectionGlide::start(const QRect &from, const QRect &to);`
- Produces: `struct SelectionSpring` with `void start(const QRect &from,
  const QRect &to)`, `bool advance(float64 seconds)` (false once every side
  has arrived) and `QRect rect(const QRect &to) const`: four `SpringValue`s
  holding the distance of each side from its target.

- [ ] **Step 1: The failing unit test**

`TestSelectionSpring` in `test_window_material.cpp`:

- started 400 px above its target, it is nearer after each 8 ms step, never
  past the target, and has arrived within 400 ms;
- started again in the middle towards a target 200 px farther, the first
  step moves at least as far as the step before it (the speed is kept),
  where the timed glide's first step after a restart is its fastest and
  unrelated;
- a target that moves by 30 px during the glide moves the rectangle by 30 px
  at once and changes nothing else;
- turned back to where it came from, it slows, turns and arrives without
  passing its start.

Run the unit test's build: it fails to compile.

- [ ] **Step 2: Implement**

- `SelectionSpring::start` sets each side's value to `from - to` plus what
  is left of a running glide's speed, with the target 0.
- `SelectionGlide::start` picks the mode: `Ui::AdvancedMotion()` gives the
  spring, otherwise the timed glide exactly as today. `step` advances by
  `Ui::SpringStep(now - last)`, stops when every side is within
  `kSpringPrecision`, after `kSpringMaxDuration`, or when
  `Ui::AdvancedMotion()` has turned false.
- Both callers pass the new row's rectangle as the target.

- [ ] **Step 3: Run the unit test, commit**

```
git add Telegram/SourceFiles/ui/ui_selection_glide.* Telegram/SourceFiles/dialogs Telegram/SourceFiles/window/window_filters_menu.cpp Telegram/SourceFiles/tests
git commit -m "Moved the selection highlight on a spring."
```

## Task 2: The pill of the small tabs

**Files:**
- Modify: `Telegram/SourceFiles/ui/controls/sub_tabs.h`, `.cpp`

- [ ] **Step 1: Implement**

- `SubTabs` owns a `SelectionGlide` that repaints the widget.
- `setActive`, when `Ui::AdvancedMotion()`, both tabs exist and the widget
  is shown, starts the glide from the old tab's rectangle (or from where a
  running glide is) to the new one, in the tabs' own coordinates.
- `paintEvent` paints the pill once, before the labels, at the glide's
  rectangle moved by the scroll; without a glide it paints as today.
  `setTabs` and a reorder stop the glide.

- [ ] **Step 2: Commit**

```
git commit -m "Glided the pill of the small tabs." -- Telegram/SourceFiles/ui/controls
```

## Task 3: Press feedback and the counter

**Files:**
- Modify: `Telegram/lib_ui/ui/widgets/buttons.h`, `.cpp`,
  `Telegram/SourceFiles/ui/controls/jump_down_button.h`, `.cpp`

- [ ] **Step 1: Implement**

- `FlatButton::onStateChanged`: when the pressed state changes, the style
  has a capsule and `AdvancedMotion()`, start `_pressAnimation` between 0
  and 1 over `kPressDuration`. `paintCapsule` shrinks the capsule around its
  center by `1 - (1 - kPressScale) * pressed`.
- `JumpDownButton::setUnreadCount`: a change from none to some, when
  `Ui::AdvancedMotion()` and the button is shown, starts `_badgeShown` from
  0 to 1 over `kBadgeDuration`. `paintEvent` paints the badge with that
  opacity and scaled from `kBadgeScale` around its center.

- [ ] **Step 2: Commit**

```
git -C Telegram/lib_ui commit -m "Shrank a pressed pill button under advanced motion." -- ui/widgets
git commit -m "Added press feedback and the jump counter's appearance." -- Telegram/lib_ui Telegram/SourceFiles/ui/controls
```

## Task 4: The reply strip

**Files:**
- Modify: `Telegram/SourceFiles/history/view/controls/history_view_compose_controls.h`, `.cpp`

- [ ] **Step 1: Implement**

- `ComposeControls` gets `_headerShownAnimation` and
  `headerShownHeight()`: `st::historyReplyHeight` scaled by the animation's
  value, or by whether the strip is displayed when nothing runs.
- The handler of `_header->visibleChanged()` compares `isDisplayed()` with
  the last target; on a change, with `Ui::AdvancedMotion()` and the composer
  shown, it starts the animation from its current value over
  `kHeaderSlideDuration` on `anim::easeOutCubic`, with `updateHeight()` as
  its callback.
- `updateHeight()` and `updateControlsGeometry()` use
  `headerShownHeight()`; the strip keeps its top at the composer's top and
  is as tall as the shown part, so the field never covers it.

- [ ] **Step 2: Measure**

The scenario times the frames of the opening strip the way A0 did and
compares them with `chat-scroll` in the same build. If a frame costs more,
the strip moves alone: the chat takes its final size at once.

- [ ] **Step 3: Commit**

```
git commit -m "Slid the reply strip open under advanced motion." -- Telegram/SourceFiles/history
```

## Task 5: The checks in the app and the record

**Files:**
- Create: `.ai\a3\scenario-small.cpp`, `.ai\a3\build-scenario.sh`,
  `.ai\a3\run.ps1` (ignored), `docs/ui-modernization/checks/animation-small.md`

- [ ] **Step 1: The scenario**

Launches: Advanced, Standard (the switch off), and the layout off.

| Check | Advanced | Standard and layout off |
| --- | --- | --- |
| Highlight, one click | On the spring's arithmetic at 16, 48 and 96 ms | On the 180 ms curve |
| Highlight, a second click at 60 ms | The next frame moves on without a stop | Starts again from rest |
| Small tabs | The pill is between the tabs at 48 ms and on the new tab at the end | On the new tab at the first frame |
| Pill button held | The pill is 3% narrower after 120 ms, the label has not moved | The same width |
| Jump counter | The badge is fainter and smaller at 50 ms | Full at the first frame |
| Reply strip | The composer's height follows the curve at 50 and 100 ms; the chat stays at its bottom | Full height at the first frame |
| Strip cancelled at 60 ms | Closes from where it is | Closed at once |

- [ ] **Step 2: The record, the design list, the tracking rows; commit**

```
git add docs/ui-modernization
git commit -m "Recorded the small new movement. [skip ci]"
```

## Not in this plan

- The other pills named above, badges in the chat list and the old chat
  screen's strip, for the reasons given.
- Any change to Standard.
