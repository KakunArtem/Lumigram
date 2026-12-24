# Ambient Color Implementation Plan (V5)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels the translucent panels take a faint color, from the open chat and the theme's accent, and the lock and start screens have a slow color glow.

**Architecture:** The tint is part of the Navigation and Conversation fills that `window_material.cpp` already computes once for all painters, so there are no seams. Its strength is limited by brightness, and the text floors count every tint the code can produce, so opening a chat changes one fill and no palette entry. The glow is V4's, given a slow pass of 30 seconds.

**Tech Stack:** C++20, Qt 6 Widgets, `test_window_material`; a disposable `-testagent` overlay for captures.

**Spec:** the [V5 record](../polish-references/v5-ambient-color/README.md) and the [polish plan](../polish-plan.md), workstream 8.

**Visual reference:** [the sheet](../polish-references/v5-ambient-color/ambient-color.png), panels A and B.

**Depends on:** V1 and V4. `lib_ui` does not change.

Date: 2026-12-24. Status: built and [checked](../checks/polish-ambient-color.md); approved by the user on 2026-12-24.
Written against tdesktop `d3b2f16cad`.

## The go

The roadmap asked for the user's go after the prototype. On 2026-12-24, before
the night, the user asked to continue without questions and "implement all
parts". That is taken as the go to build. They approved the look later that day,
and one setting turns all of it off.

Choices made without asking, each easy to change:

| # | Question | Built | Why |
| --- | --- | --- | --- |
| 1 | Panels, lock background, or both | Both | "All parts" |
| 2 | Gradient or even tint | Even | About 25 widgets paint their own piece of a panel. A gradient would show edges between them. |
| 3 | Color source | The open chat's color in the conversation, the accent in the chat list | The sheet's rule |
| 4 | On or off at first | On | So the user sees it; the switch is in Chat settings |
| 5 | Lock motion | One pass of 30 seconds each time the window becomes active, then still | The sheet's loop would keep a locked computer busy |
| 6 | Grain | Not built | The sheet calls it optional and its weakest idea, and most solid places do not paint through the shared fill, so it would be patchy |

## What the code showed

- **Exact brightness matching gives nothing by day.** The day panel's fill is
  white, and the only color as bright as white is white. The tint may
  therefore change brightness a little, up to a fixed ratio, and the text
  entries are raised against it. This is the sheet's second rule.
- **The usual "fills changed" signal ends running slides.** Opening a chat
  must not do that, so a chat's tint has its own repaint signal. Slides use
  transparent pictures over the live fill, so a change in the middle is safe.
- **Fills are shared by all windows.** The color follows the window in use.
- **Without transparency there is no tint.** Solid panels do not use the
  shared fills. The glow works in both.

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- With the layout off, or with the new setting off, captures are identical to
  before.
- Text keeps the targets of the adjustment rules (4.5:1, 5.4:1 where a pill
  lies on top, 3:1 for icons) on every tint.
- Opening a chat never changes a palette entry.
- Nothing in the main window animates.

## Review Focus

- **Contrast in a weak theme.** The tint may make a panel at most 5 points
  more opaque, and must fall back to today's fill where it cannot pass. Pinned by Task 1 Step 1.
- **A slide while the chat changes.** Pinned by Task 2 Step 3.
- **A stale piece.** A widget that does not repaint keeps the old tint. Pinned
  by Task 2 Step 3, comparing the kept picture with a fresh one.
- **Two windows with different chats.** Accepted: the color follows the active
  window.
- **The glow against the title bar.** The title is another widget; the glow
  must fade out before it. Pinned by Task 3 Step 2.
- **The lock screen left open.** The timer must stop after the pass, when the
  window is inactive or hidden, and with "Interface animations" off. Pinned by
  Task 3 Step 2.

## Task 1: The tint and its contrast

**Files:** `window/window_material_fills.{h,cpp}`, `tests/test_window_material.cpp`

- [x] **Step 1: Failing tests** for `AmbientFill(fill, color, dark)`: alpha
  kept, brightness within the ratio, hue toward the color, no color gives the
  same fill, and text raised against all tints reaches its target over both
  ends of the acrylic range, in several palettes.
- [x] **Step 2: Implement** and record the figures.

## Task 2: Panels

**Files:** `ui/ui_material.{h,cpp}`, `window/window_material.{h,cpp}`,
`window/window_session_controller.cpp`, `settings/sections/settings_chat.cpp`,
`lang.strings`

- [x] **Step 1:** `Ui::Material::ReplaceFill`, which replaces one fill
  and repaints without the "fills changed" signal.
- [x] **Step 2:** the setting, the chat's color, the floors, and the switch in
  Chat settings.
- [x] **Step 3: Test in the real window:** each chat color, day and night;
  setting off and layout off identical to before; a slide survives; no stale
  piece; palette entries unchanged by opening a chat.

## Task 3: Lock and start screens

**Files:** create `window/window_ambient_glow.{h,cpp}`; `ui/ui_brand.{h,cpp}`,
`window/window_lock_widgets.{h,cpp}`, `intro/intro_widget.{h,cpp}`

- [x] **Step 1:** the glow takes a drift from 0 to 1; at 0 it is V4's still
  frame. The lock screen paints it under its card.
- [x] **Step 2: Test:** the still frame, the middle and the end of a pass; the
  seam at the title; every way it stops; its cost.

## Task 4: Review and record

- [x] Independent review and fixes.
- [x] Clean build, `checks/polish-ambient-color.md` with pictures, the
  trackers.
- [x] The user's look.
