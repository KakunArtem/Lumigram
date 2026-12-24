# Smooth Wheel Scrolling Prototype Plan (P3)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (used for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Find out whether mouse wheel scrolling on a spring feels better without feeling late, and whether a chat can repaint on every frame of it within the budget; leave a go or no-go record with figures.

**Architecture:** In the wheel-notch branch of `Ui::ElasticScroll`, behind an experimental option and the "Advanced animations" switch, a notch from a mouse wheel no longer moves the content at once. It adds its distance to the target of a spring kept beside the scroll area, and the spring's steps move the content. Everything else that scrolls, touchpads included, is untouched.

**Tech Stack:** C++20, Qt 6.12 Widgets, `lib_ui` fork branch `soft-panels`, `Ui::Spring`, a disposable `-testagent` scenario with `Test::RunClockedFrames` and the frame meter of the baseline.

**Spec:** the [animation plan](../animation-plan.md), prototype P3.

**Depends on:** [A1](2026-12-24-animation-switch.md) for the spring and the switch, and the [baseline](../checks/animation-baseline.md).

---

Date: 2026-12-24. Status: done the same day, see the
[record](../decisions/wheel-scrolling.md). The user asked for the plans to
be built one after another without waiting for approval.

## What the user will see

Only with the experimental option "Smooth mouse wheel scrolling" on and
"Advanced animations" on: one notch of a mouse wheel glides the list or the
chat to its new place in about a sixth of a second in place of a jump, and
quick notches add up without losing speed. A touchpad scrolls as today. With
the option off, which is the default, nothing changes.

## Values

| Value | Constant | File |
| --- | --- | --- |
| 40 radians a second, critically damped | `kWheelResponse` | `lib_ui/ui/widgets/wheel_flight.cpp` |
| Option id `smooth-wheel-scroll` | `Ui::kOptionSmoothWheel` | the same file |

## Decided while planning

- **A faster spring than the highlight's.** The shared 28 radians a second
  covers 41% of a notch in 50 ms; at 40 it covers 59% in 50 ms and 91% in
  100 ms, and settles in about 165 ms. Scrolling must not feel late.
- **What counts as a mouse wheel.** An event with no scroll phase, no pixel
  distance, not from a touchpad device, whose angle is a whole number of
  notches (a multiple of 120). On Windows a precision touchpad arrives as
  the same kind of event with small angles, so the last test is what keeps
  it direct. A free-spinning wheel that sends fractions stays direct too.
- **The state lives beside the scroll area, not in it.** A map from the
  scroll area to its flight, in `elastic_scroll.cpp`, emptied when the area
  dies. `elastic_scroll.h` is included by most of the app; a prototype that
  may be removed should not cost two full rebuilds. A version to keep puts
  the flight in the class.
- **Someone else moves the content during a flight** (a jump to a message,
  history added above, the scroll bar): the flight sees the position is not
  where it left it, moves its target by the same distance and goes on from
  the new position with no speed. After the review: a flight moved from
  outside on two frames in a row stops, and a direct wheel event lands it.
- **Ctrl and Shift**, which scroll a page per notch, glide as well.
- **Only vertical content that is at rest.** During an overscroll or its
  return the notch is handled as today.

## Global Constraints

- The option is off by default and nothing changes with it off.
- `elastic_scroll.h` is not changed.
- The content never ends anywhere but where the same notches would have put
  it at once.
- The request for more content at the bottom is still made when the notch
  arrives.
- No comments beyond the allowed reason lines; nothing pushed.

## Review Focus

- The scroll area destroyed during a flight, and from inside a step.
- A flight against the top or the bottom edge.
- `scrollTo` from outside during a flight.
- A touch or touchpad gesture starting during a flight.

## File structure

| File | Change |
| --- | --- |
| `lib_ui/ui/widgets/wheel_flight.{h,cpp}` (new) | The option, `Ui::SmoothWheel()`, the test for a mouse wheel notch, the flight (a spring and the last position it applied) |
| `lib_ui/CMakeLists.txt` | The new files |
| `lib_ui/ui/widgets/elastic_scroll.cpp` | The notch branch and the map |
| `SourceFiles/settings/settings_experimental.cpp` | The option's row |
| `.ai\p3\` scenarios and scripts (ignored) | The checks |
| `docs/ui-modernization/decisions/wheel-scrolling.md` | The record |

## Task 1: The prototype

- [x] **Step 1: `wheel_flight`**: the option, the gate, the notch test, the
  flight.
- [x] **Step 2: The notch branch** in `ElasticScroll::handleWheelEvent`.
- [x] **Step 3: Build Debug, commit** `lib_ui` "Added a prototype of smooth
  mouse wheel scrolling." and the app "Listed the smooth wheel scrolling
  prototype."

## Task 2: The checks and the record

- [x] **Step 1: Function**, hidden window: one notch read at 16, 50, 100
  and 250 ms against the spring; three quick notches end where three jumps
  would; a notch at the bottom edge; a jump from outside during a flight;
  a touchpad-like event moves at once; the option off and Advanced off move
  at once.
- [x] **Step 2: Cost**, the real window: frames and paint time of a chat
  while notches arrive, with the option on and off, and the time from a
  notch to the first movement.
- [x] **Step 3: One fresh-reader review.**
- [x] **Step 4: The record** `decisions/wheel-scrolling.md`, go or no-go
  (no-go if unclear), tracking rows, commit

```
git add docs/ui-modernization
git commit -m "Recorded the smooth wheel scrolling prototype. [skip ci]"
```

## Not in this plan

- Touchpads, touch screens, the scroll bar and keys.
- Horizontal scroll areas.
- Any change to the animation timer.
