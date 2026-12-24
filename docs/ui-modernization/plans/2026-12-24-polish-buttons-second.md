# Buttons, Second Round, Implementation Plan (V8 continued)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels the button shape of V8 reaches the places its record left for later: boxes with one wide button, buttons that keep an old corner, and the bottom buttons of topics, comments, pinned messages and search.

**Architecture:** No style is edited one by one where a rule does it. A wide box button takes a soft height through one more toolkit hook, `ResolveButtonRadius` raises an old 6 or 8 px corner to the soft one, and the bottom buttons take the capsule styles that already exist.

**Tech Stack:** C++20, Qt 6 Widgets, `.style` files, `test_window_material`; a disposable `-testagent` overlay for captures. `lib_ui` changes on its fork's `soft-panels` branch.

**Spec:** what V8's record [left for later](../checks/polish-buttons.md#what-is-left).

**Visual reference:** the [V8 sheet](../polish-references/v8-buttons/README.md), option 2, 36 px for a screen's main button.

**Depends on:** V8. Starts after V5 is committed.

Date: 2026-12-24. Status: built, reviewed and [checked](../checks/polish-buttons-second.md);
approved by the user on 2026-12-24.

## The go

On 2026-12-24 the user asked, before the night, to continue without questions
and "run all other parts of the plan also". They approved the look later that day.

## Choices made without asking

| # | Question | Plan | Why |
| --- | --- | --- | --- |
| 1 | Height of a wide box button | 36 px, from 38 to 44 px | The height the user approved for sign-in and lock |
| 2 | Its width | Still the whole box | The box is built around one action; only the height made it heavy |
| 3 | Old corners of 6 and 8 px | 10 px | One corner for every button, as V8 decided |
| 4 | Bottom buttons in chat sections | The capsule of the main chat | They are the same buttons on another screen |
| 5 | Other tall buttons | Only where the screen can be opened and looked at here | A layout nobody has seen is not changed blind |

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- With the layout off nothing changes.
- No button loses its action, its icon or its place in the tab order.

## Review Focus

- **Labels painted by a child widget** (stars, prices, counters) must stay
  centered at the new height.
- **Code that reads a box style's `button.height` or `buttonHeight`** for its
  own layout. Each reader is checked against the new height.
- **Badges.** A small badge with its own corner must not become a pill.
- **Pills.** A style with a corner of half its height stays a pill.

## Task 1: Corners

**Files:** `lib_ui/ui/widgets/soft_controls.{h,cpp}`, `tests/test_window_material.cpp`

- [x] Failing unit checks: 6 px at 36 and 42, 8 px at 26 and 34 become 10;
  badges of 11 to 18 px and pills keep theirs; an unset hook changes nothing.
- [x] The rule.

## Task 2: Wide box buttons

**Files:** `lib_ui/ui/layers/box_layer_widget.{h,cpp}`, `lib_ui/ui/widgets/{buttons,soft_controls}.{h,cpp}`, `window/window_soft_panels.cpp`

- [x] The hook, unset by default.
- [x] Captures of several wide boxes (after only; none were taken before), with a plain label, with
  a child label and with two states; the layout off unchanged.

## Task 3: Bottom buttons in chat sections

**Files:** `history/view/controls/history_view_bottom_controls.cpp`, `history/view/controls/history_view_compose_search.cpp`, `history/view/history_view_pinned_section.cpp`, `history/admin_log/history_admin_log_section.cpp`

- [x] The capsule styles; captures of each (after only).

## Task 4: Review and record

- [x] Independent review and fixes, a clean build, the record, the trackers.
- [x] The user's look.
