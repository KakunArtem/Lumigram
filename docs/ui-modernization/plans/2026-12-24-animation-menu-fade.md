# Menu Item Fade Prototype Plan (P1)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (used for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [x]`) syntax for tracking.

**Goal:** Find out whether a menu's content can fade in over the frosted menu window without flicker, an empty first frame or a visible delay, and leave a go or no-go record with frames.

**Architecture:** The frosted menu window still appears at once. Behind an experimental option the menu takes a picture of its content alone, hides its children for 120 ms and paints the picture fading in and rising over its own fill. It reuses the menu's existing opacity animation and picture members, so `popup_menu.h` does not change. The picture is made transparent by a grab switch beside the fill it replaces, in `ui_popup_backdrop`.

**Tech Stack:** C++20, Qt 6.12 Widgets, `lib_ui` fork branch `soft-panels`, a disposable `-testagent` scenario with `Test::RunClockedFrames`, a real window on the desktop for the frosted menu.

**Spec:** the [animation plan](../animation-plan.md), prototype P1.

**Depends on:** [A1](2026-12-24-animation-switch.md) and the frosted menus of the [popup Acrylic decision](../decisions/popup-acrylic.md).

---

Date: 2026-12-24. Status: done the same day
([record](../decisions/menu-item-fade.md)); the user asked for the plans to
be built one after another without waiting for approval.

## What the user will see

Only with the experimental option "Fade menu items in" on, "Advanced
animations" on and frosted menus on: a menu's window appears at once, and
its items fade in over 120 ms while rising by the small rise a toast uses.
With the option off, which is the default, menus are exactly as today.

## Values

| Value | Constant | File |
| --- | --- | --- |
| 120 ms, `anim::easeOutCubic` | `kContentFadeDuration` | `lib_ui/ui/widgets/popup_menu.cpp` |
| The toast's rise, `8px` | `Ui::SoftToastRise()` | set by the app from `softPanelsToastRise` |
| Option id `popup-content-fade` | `Ui::Platform::kOptionPopupContentFade` | `lib_ui/ui/platform/ui_popup_backdrop.cpp` |

## Decided while planning

- **The rise is the toast's 8 px, not 6 px.** The toolkit already has one
  small rise pushed from the app's style. A second value two pixels smaller
  would need its own hook for a prototype.
- **Menus opened from the keyboard.** A submenu knows how it was opened and
  stays instant from the keyboard. A top menu does not know: every caller
  passes a point. The prototype fades those too, and the record says so.
- **Menus with the reaction strip** are not frosted and keep their own
  animation.
- **Closing stays instant.**

## Global Constraints

- The option is off by default and nothing changes with it off.
- `popup_menu.h` is not changed: the fade reuses `_a_opacity` and `_cache`,
  which a frosted menu never uses today.
- A menu hidden, closed or reused on the way never stays without its items.
- No comments beyond the allowed reason lines; durations as `constexpr
  crl::time`; nothing pushed.

## Review Focus

- A reused submenu, hidden in the middle of the fade, opens next time with
  its items.
- The non-frosted paths of `startShowAnimation`, `startOpacityAnimation`,
  `paintEvent` and `hideFinished` are untouched.

## File structure

| File | Change |
| --- | --- |
| `lib_ui/ui/platform/ui_popup_backdrop.{h,cpp}` | The option, `PopupContentFade()`, `SetPopupContentGrab(bool)`; `FillPopupBackground` fills transparent while grabbing |
| `lib_ui/ui/widgets/popup_menu.cpp` | The frosted branch of `startShowAnimation`, the opacity branch of `paintEvent`, clean-up in `opacityAnimationCallback`, `startOpacityAnimation`, `hideFinished`; `showPrepared` and `popupSubmenu` keep keyboard-opened submenus instant |
| `SourceFiles/settings/settings_experimental.cpp` | The option listed under Interface |
| `.ai/p1/scenario-menu.cpp` | The check, not committed |

## Task 1: The prototype

- [x] **Step 1: The option and the grab switch** in `ui_popup_backdrop`.
  `PopupContentFade()` is the option's value and `Ui::AdvancedMotion()`.
- [x] **Step 2: The show.** In the frosted branch of
  `PopupMenu::startShowAnimation`, when `PopupContentFade()`: show the
  children, grab them into `_cache` with the grab switch on and no fill of
  its own, hide the children, set `AnimatePhase::StartShow`, and start
  `_a_opacity` from 0 to 1.
- [x] **Step 3: The paint.** In the `_a_opacity.animating()` branch of
  `paintEvent`, a frosted menu paints its fill and then the picture at the
  animation's opacity, lowered by the rise times what is left.
- [x] **Step 4: The end and the interruptions.** At the end the children
  are shown in the same callback, before the next paint, and the picture is
  dropped. `startOpacityAnimation` and `hideFinished` show the children and
  drop the picture when one is still up.
- [x] **Step 5: Build** Debug; **commit** in `lib_ui` "Added a prototype of
  menu items fading in." and in the app "Listed the menu item fade
  prototype."

## Task 2: The check and the record

- [x] **Step 1: Scenario** in a real window with frosted menus: a menu with
  five items opened with the option on and off. Frames at 0, 40, 80 and
  130 ms: the items' share against the curve, the rise, the fill present in
  every frame, the settled menu equal to the menu with the option off. A
  menu hidden at 40 ms and opened again has its items. The time `popup()`
  takes with and without the picture.
- [x] **Step 2: The screen itself.** Captures of the desktop while a menu
  opens, as far as the desktop can be captured unattended, for an empty or
  flickering frame.
- [x] **Step 3: Record** `decisions/menu-item-fade.md` with the frames, the
  limits and go or no-go. Unclear means no-go: the option stays off.
- [x] **Step 4: Tracking rows**; commit "Recorded the menu item fade
  prototype. [skip ci]".

## Not in this plan

- Fading the items out on close.
- Menus without the frosted backdrop.
- Telling a top menu opened from the keyboard from one opened by the mouse.
