# Larger Transitions Implementation Plan (A4)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (used for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [x]`) syntax for tracking.

**Goal:** Build the three larger transitions of group 3, each as its own candidate with its own measurement and its own yes or no: dialogs that grow as they fade in, a chat that slides to its new place in the list, and a screen change by a short move and a fade.

**Architecture:** Each candidate changes how an existing transition is painted and asks `Ui::AdvancedMotion()` when it starts. The dialog scales the picture `LayerStackWidget::BackgroundWidget` already holds. The chat list gets one small helper, `Dialogs::MovedRowSlide`, beside `RemovedRowSlide`, that turns one move into paint offsets. The screen change is a second way for `Window::SlideAnimation` to paint its two pictures, asked for by the three callers that paint a background under them.

**Tech Stack:** C++20, Qt 6.12 Widgets, `lib_ui` fork branch `soft-panels`, a disposable `-testagent` scenario with `Test::RunClockedFrames`, and the baseline's frame-timing scenario.

**Spec:** the [animation plan](../animation-plan.md), workstream A4.

**Visual reference:** group 3 of the [try-it page](../animation-references/README.md#cards).

**Depends on:** [A1](2026-12-24-animation-switch.md), [A2](2026-12-24-animation-pacing.md) for the dialog's curve, and the [baseline](../checks/animation-baseline.md).

---

Date: 2026-12-24. Status: done the same day
([record](../checks/animation-larger.md)); the screen change ended up
limited to the translucent window. The user asked for the plans to be built
one after another without waiting for approval. Written against tdesktop
`a0d7f5d057` and `lib_ui` `11f1948c`.

## What the user will see

With "Advanced animations" on:

| Where | Standard, as today | Advanced |
| --- | --- | --- |
| A dialog opening or closing | Fades | Fades and grows from 96% to its size; closing, it shrinks back the same way |
| A chat that changes its place in the list (a new message, a pin) | Jumps | Slides to its new place in 200 ms; the chats between make room |
| Going forward to a screen or back (a profile, a topic, a chat in the narrow layout) | The new screen slides across the full width in 240 ms | The old screen fades out in 100 ms; the new one moves 24 px and fades in over 200 ms |

With the switch off, or the layout off, all three are exactly as today.

## Values

| Value | Constant | File | Card |
| --- | --- | --- | --- |
| 0.96 | `kSoftShowScale` | `lib_ui/ui/layers/layer_widget.cpp` | Dialogs with a scale |
| 200 ms, `anim::easeOutCubic` | `kMoveDuration` | `SourceFiles/dialogs/dialogs_moved_row_slide.cpp` | Chats changing places |
| 200 ms, `anim::easeOutCubic`; the old screen gone at half of it | `kShortMoveDuration` | `SourceFiles/window/window_slide_animation.cpp` | Moving to another screen |
| `24px` | `slideShortShift` | `SourceFiles/window/window_soft_panels.style` | Moving to another screen |

## Decided while planning

- **The dialog's scale follows its opacity both ways.** The card shows it
  growing. Tying the size to the opacity makes a dialog closed while it
  opens turn back without a jump, and needs no state. Only boxes scale; the
  Settings layer is too large a picture to scale on every frame.
- **Chats changing places: one move at a time.** A move that arrives while
  another runs lands both at once. A move runs only when both places are
  fully in view, the list is not being scrolled or dragged, and the list
  does not jump its scroll for it. A running highlight glide is landed when
  a move starts, and a move is landed when a glide starts.
- **The frozen list is left alone.** While the pointer moves over the list
  the app delays moves and then applies them without saying what moved.
  Those stay instant.
- **Clicks during the 200 ms** go to the row's final place, which is where
  the list already has it.
- **The screen change is asked for by three callers**:
  `Window::SectionWidget::showAnimated`, `HistoryWidget::showAnimated` and
  `Dialogs::Widget::startSlideAnimation`. They paint a background under the
  two pictures, which a fade needs. The intro, the lock screen, the main
  widget after signing in and the folder tabs keep their slide; so do the
  sideways pages inside Settings, which already fade.
- **A move in the multi-column layout by a click in the chat list** does not
  animate today and still does not.

## Stop rule

For each candidate, one animated frame is compared with one frame of the
same transition with the switch off, in the same Debug build, with
transparency on and off. A candidate that paints more than 15% longer at
the median, or adds late frames, is dropped or simplified, and the record
says which. The screen change must not cost more than the slide. For the
chat list, "today's frame" is the one repaint of the rows between the two
places.

## Global Constraints

- All [ground rules](README.md#ground-rules), the polish plan's
  [global constraints](../polish-plan.md#global-constraints) and the
  animation plan's [added lines](../animation-plan.md#global-constraints).
- **Cost in Debug**, as in [A3](2026-12-24-animation-small.md#global-constraints).
- **The state changes first.** The list is already in its new order and the
  new screen is already built when anything moves.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.
- `lib_ui` is committed in the fork before the app's pin. Nothing is pushed.
  No attribution trailers.

## Review Focus

- **A dialog closed while it opens**, opened over Settings, and opened with
  the main menu shown.
- **The list changing under a move**: a second move, a chat removed, the
  list rebuilt, a folder switched, a drag started, the window resized.
- **A row repainted alone during a move** (typing, a badge) and the paint
  left behind outside the moved rows.
- **A screen change started while one runs**, and with transparency on,
  where the two pictures are translucent.
- **Standard and layout off:** the same frames as before this plan.

---

## File structure

| Path (under `Telegram/`) | Change |
| --- | --- |
| `lib_ui/ui/layers/layer_widget.cpp` | The box's picture painted scaled |
| `SourceFiles/dialogs/dialogs_moved_row_slide.h`, `.cpp` (new), `CMakeLists.txt` | One move turned into paint offsets |
| `SourceFiles/dialogs/dialogs_inner_widget.h`, `.cpp` | Start, stop and paint the move |
| `SourceFiles/window/window_slide_animation.h`, `.cpp`, `window_soft_panels.style` | The short move and fade |
| `SourceFiles/window/section_widget.cpp`, `history/history_widget.cpp`, `dialogs/dialogs_widget.cpp` | Ask for it |

## Task 1: Dialogs with a scale

**Files:**
- Modify: `Telegram/lib_ui/ui/layers/layer_widget.cpp`

- [x] **Step 1: The failing check**

In the scenario, an inform box is opened and read at 60 ms: the width of
the box's picture, found by its opaque body against the dimmed window, is
under its final width with Advanced on and equal to it otherwise. Closed at
60 ms into opening, the next frame is no wider than the one before.

- [x] **Step 2: Implement**

In `BackgroundWidget::paintEvent`, the block that paints `_layerCache`: with
`AdvancedMotion()` and an opacity under 1 the picture is drawn into its
rectangle shrunk around its centre by `kSoftShowScale + (1 - kSoftShowScale)
* opacity`, with smooth scaling, in the mirrored place for right-to-left.
At opacity 1 the old call runs unchanged.

- [x] **Step 3: Check, measure `dialog-open` and `dialog-close`, commit**

```
git -C Telegram/lib_ui commit -am "Scaled a box's picture as it fades under advanced motion."
```

## Task 2: Moving to another screen

**Files:**
- Modify: `Telegram/SourceFiles/window/window_slide_animation.h`, `.cpp`,
  `window_soft_panels.style`, `section_widget.cpp`,
  `history/history_widget.cpp`, `dialogs/dialogs_widget.cpp`

**Interfaces:**
- Produces: `void SlideAnimation::setShortMove(bool enabled);`. `start()`
  keeps it only for the sideways slide without `setWithFade` and without a
  duration of the caller's own.

- [x] **Step 1: The failing check**

A screen is opened forward and read at 50 and 120 ms in a band of the
message area: with Advanced on the frame is the old picture under the new
one at the curve's opacity and shift, within a small tolerance; with it off
the right part of the frame is the new picture at full strength, as the
slide paints it. Back is read the same way with the shift mirrored.

- [x] **Step 2: Implement**

- `start()`: with the short move the duration is `kShortMoveDuration` and
  the curve linear; the two eases are applied in the paint.
- `paintContents`: the leaving picture at its place, opaque when the window
  is not translucent and fading to nothing by half the time when it is;
  the arriving picture `slideShortShift` away from its place on the side it
  comes from, moving in and fading in on `anim::easeOutCubic`. The
  painter's opacity is put back.
- The three callers pass `Ui::AdvancedMotion()`.

- [x] **Step 3: Check, measure `section-forward` and `section-back`, commit**

```
git add Telegram/SourceFiles/window Telegram/SourceFiles/history/history_widget.cpp Telegram/SourceFiles/dialogs/dialogs_widget.cpp
git commit -m "Changed screens by a short move and a fade under advanced motion."
```

## Task 3: Chats changing places

**Files:**
- Create: `Telegram/SourceFiles/dialogs/dialogs_moved_row_slide.h`, `.cpp`
- Modify: `Telegram/CMakeLists.txt`, `dialogs/dialogs_inner_widget.h`, `.cpp`

**Interfaces:**
- Produces: `class Dialogs::MovedRowSlide` with `void start(Key key, int
  from, int to, int height)`, `void stop()`, `bool animating() const`,
  `Key key() const`, `int top() const`, `int height() const` (the band that
  moves, in the list's own coordinates) and `int shift(Key key, int top)
  const`: how far from its place a row is painted now.

- [x] **Step 1: The failing check**

In the scenario a message is added to the eighth chat. Read at 50 and
120 ms, that row and the seven above it are where the curve puts them with
Advanced on, and in their final places otherwise. A second message to
another chat at 60 ms lands both. A row repainted alone during the move
leaves the list as a whole-list repaint paints it.

- [x] **Step 2: Implement**

- `MovedRowSlide`: one `Ui::Animations::Simple`. The moved row is painted
  `(from - to) * left` away; a row between the two places is painted one
  row's height away, back towards where it was.
- `InnerWidget::handleChatListEntryRefreshes`: where a move is repainted
  today, start the slide when the conditions under "Decided while
  planning" hold, otherwise stop it.
- `InnerWidget::paintEvent`: while a slide runs and the repaint touches its
  band, the band is filled, every row of it is painted at its offset and
  the moved row last.
- Stopped by `refresh()`, by a drag and by the start of a highlight glide.

- [x] **Step 3: Check, measure `list-move`, commit**

```
git add Telegram/CMakeLists.txt Telegram/SourceFiles/dialogs
git commit -m "Slid a chat to its new place in the list under advanced motion."
```

## Task 4: The record

**Files:**
- Create: `.ai\a4\scenario-larger.cpp`, `.ai\a4\scenario-cost.cpp`,
  their build and run scripts (ignored),
  `docs/ui-modernization/checks/animation-larger.md`

- [x] **Step 1: Each candidate's yes or no** by the stop rule, with the
  figures; a dropped candidate's code is reverted.
- [x] **Step 2: One fresh-reader review** of what stayed.
- [x] **Step 3: The record, the design list, the tracking rows; commit**

```
git add docs/ui-modernization
git commit -m "Recorded the larger transitions. [skip ci]"
```

## Not in this plan

- The Settings layer's own show and hide, the media viewer and menus.
- Moves the frozen list applies late.
- Any change to Standard.
