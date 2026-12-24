# Advanced animations switch checks (A1)

Date: 2026-12-24. Done: built and checked; the look waits for the user. Plan:
[switch](../plans/2026-12-24-animation-switch.md). Roadmap:
[animation plan](../animation-plan.md).

Built on `a8a304fac3` with `lib_ui` `2abcc7fd`, plus this change in both
(`37e578d266`, `lib_ui` `4aa1f286`). Windows: 11 Pro, build 26300. Interface
scale: 100%. Debug build.

## What changed

- Settings > Advanced > Power Usage has a new switch, **Advanced
  animations**, under the list of power saving options. It is shown only
  with the Soft Panels layout and is on at first.
- While "Interface animations" is unchecked in that box, or a battery saving
  mode forces everything off, the switch shows a lock and does not react.
- The choice is stored when the box is saved, under its own name
  (`advanced_animations`), and survives a restart and the last sign-out.
- Nothing moves differently yet. The switch decides one answer,
  `Ui::AdvancedMotion()`, that the later animation work asks. The answer is
  yes only when the switch is on, the layout is on, animations are on and
  Windows' "Animation effects" are on.
- The toolkit has a spring, `Ui::Spring`, for movement that can be given a
  new target on the way. It never passes its target.

![The switch](images/animation-switch/box.png)

![Locked while Interface animations is unchecked](images/animation-switch/box-locked.png)

## How it was checked

A unit test for the arithmetic and the rule, and a disposable `-testagent`
scenario in the real app with a hidden window, offline, in fresh profiles:
two launches with the layout on (the second reads what the first stored)
and one with it off.

## Rows

| Row | Result |
| --- | --- |
| Unit test | Pass: `test_window_material`, 650 checks. Before the new files were in the build it failed to link, as expected. |
| Runs | Pass: 41, 9 and 8 checks in the three launches, no failures. |
| The answer | Pass. It follows Windows' setting as read at start; it turns off and comes back with animations disabled, with battery saving, and with "Interface animations" unchecked. Each of the 16 combinations of the four conditions gives the expected answer in the unit test. |
| The box | Pass. One row with the layout on, none with it off. A click turns it off, nothing is stored before Save, Save stores it, turns the answer off, leaves the other options alone and closes the box. |
| The lock | Pass. With "Interface animations" unchecked the row shows a lock and a click changes nothing. |
| Stored | Pass. Off is read back after a restart and survives the reset of the last sign-out; turned on again it follows Windows. |
| Layout off | Pass. The preference is on, the answer is off, the box is the old one. |
| Spring | Pass. Six frames at fixed times lie where the arithmetic says, within 0.01. It only moves forward and never passes; a frame 300 ms late counts as 20 ms; a new target keeps the place and goes on; the answer turning off lands it at the next tick; without Advanced a target is reached at once. |
| Spring at rest | Pass. It arrives on the app's own ticks (33 callbacks) and then asks for none. A very slow one lands after one second. |

## Review

A fresh reader found one fault. It was reproduced by a failing check and
fixed:

- A new target given from the spring's own callback, on the tick it lands,
  left it stuck short of that target, and the callback never saw the spring
  at rest. Two checks failed on the old code and pass now: the spring stops
  before it reports its last step.

Smaller points taken: the callback is copied before it is called, and a
spring cannot be copied. One point is left for the look: on a device with a
battery the switch's note sits directly above the battery block's divider.

## Changes while building

- The switch uses a toggle style with a lock icon
  (`powerSavingButtonLocked`). The row's usual style has none, so the first
  build ignored clicks without showing why.
- A spring given the exact place it is at now stops instead of keeping a
  leftover speed.

## Not verified

- **Windows' "Animation effects" switched while the app runs.** The read at
  start is compared with Windows; the change notification is wired the same
  way as the transparency setting's but was not exercised.
- **A device with a battery**, and a **remote session**, where Windows turns
  its animation effects off.
- **The look**, which is the user's to judge.
