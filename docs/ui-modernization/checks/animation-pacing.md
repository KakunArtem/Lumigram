# Pacing checks (A2)

Date: 2026-12-24. Done: built and checked; the feel waits for the user. Plan:
[pacing](../plans/2026-12-24-animation-pacing.md). Roadmap:
[animation plan](../animation-plan.md).

Built on `708d898b6a` with `lib_ui` `4aa1f286`, plus this change in both
(`b63773f7d0`, `lib_ui` `895051a2`). Windows: 11 Pro, build 26300. Interface
scale: 100%. Debug build.

## What changed

With the Soft Panels layout on, five movements the app already had start
fast and settle. They follow the layout, not the "Advanced animations"
switch, because nothing new moves and nothing costs more. With the layout
off every one of them runs exactly as before.

- **The line under a tab** (Settings, shared media, the info pages) settles
  on `anim::easeOutCubic` in the same 150 ms. The tab's own action still
  fires after the same time.
- **The jump-to-bottom button**, and its neighbours for mentions and
  reactions, come up and leave on the same curve.
- **A jump to a message or to the bottom** of a chat settles on the same
  curve. It used to start slowly on every long jump.
- **A toast** in the middle of the window rises 8 px as it fades in, and
  leaves in 160 ms, sinking the same 8 px. It used to fade out for a whole
  second. Toasts attached to an edge are unchanged.
- **A dialog** fades in on the settling curve and closes in 130 ms in place
  of 200 ms. The dim behind it leaves on the dialog's curve.

## How it was checked

A disposable `-testagent` scenario in the real app with a hidden window,
offline, in fresh profiles. It reads each movement at chosen moments after
it starts and compares the reading with the curve, once with the layout on
and once with it off. It was run against the old code first: with the
layout on every curve row failed, as it should.

## Rows

Each figure is the share of the way travelled at the stated time.

| Row | Layout on | Layout off |
| --- | --- | --- |
| Runs | Pass: 34 checks, no failures | Pass: 33 checks, no failures |
| Old code, same checks | 14 pass, 20 fail: every curve row | The old behaviour passes |
| Tab line, 150 ms | 0.70 at 50 ms, 0.97 at 101 ms: `easeOutCubic` | 0.34 and 0.67: linear |
| Toast rising | 2 px below its place at 65 ms, in place at 132 ms | In place from the first frame |
| Toast leaving | 4 px below its place 81 ms in; gone within 300 ms | In place; still there after 300 ms |
| Dialog opening, 200 ms | 0.67 at 65 ms, 0.95 at 131 ms: `easeOutCubic` | 0.31 and 0.64: linear |
| Dim behind it, opening | 0.73 and 0.94: `easeOutCirc`, as before | The same |
| Dialog closing | 0.68 at 42 ms, 0.96 at 86 ms, gone at 149 ms: 130 ms | 0.21, 0.44 and 0.75 of 200 ms |
| Jump button, 150 ms | 0.71 at 50 ms, 0.96 at 100 ms | 0.33 and 0.67 |
| Jump to the bottom, 240 ms | 0.69 at 78 ms, 0.96 at 158 ms: `easeOutCubic` | 0.25 and 0.74: `sineInOut` |

## Review

A fresh reader traced the layer stack, the toast, the slider and the scroll
and found nothing above minor: a box closed while it opens, a box opened
while another closes, a box closed over Settings, closing everything with
the main menu shown, layers with their own duration, the instant paths, a
toast replaced on the way, a window resized under a toast, and every start
call with the layout off. Three minor points are left as they are:

- When the place a jump is heading for moves on the way (older messages
  load, a message changes height), the correction leg in
  `Tgw::ScrollFlight::continueFrom` still runs on its own slow-start curve.
- The passport form waits a second after its "saved" toast before it
  closes; the toast is now gone sooner than that.
- The harness notes on toasts (`test_toast_capture.h` and its two pages)
  still name the one-second fade. Their waits are upper bounds and still
  hold.

## Differences from the animation plan

- The jump button got the curve only. Growing from 0.9 was left out: the
  button already slides, and a second movement on it needs the look first.
- The "tab action" row was dropped: a tab chosen from code fires at once,
  and the delay for a click is untouched.
- A toast sinks as it leaves. The plan only named the rise.
- The 130 ms close applies when the layer gave no duration of its own and
  the main menu is not shown.

## Not verified

- **The old chat screen** (`HistoryWidget`, used only with the modern chat
  view option off). It got the same one-line change as the screen that was
  measured.
- **Closing with the main menu shown** and **layers with their own
  duration**: read by the reviewer, not measured.
- **Cost.** Nothing new is painted, so no frame times were taken.
- **The feel**, which is the user's to judge.
