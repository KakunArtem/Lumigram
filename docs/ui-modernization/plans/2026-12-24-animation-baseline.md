# Animation Baseline Measurement Implementation Plan (A0)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Record what today's main transitions cost per frame and how evenly their frames come, in an optimized build on the user's display, so that every later animation workstream has figures to compare against.

**Architecture:** A Release build without link-time optimization and with the test harness runs a disposable `-testagent` scenario. The scenario opens the real main window on the desktop with a made-up offline session, runs each transition at real speed, and times every frame with an application event filter. A script turns the logs into the tables of one record. No product file changes.

**Tech Stack:** C++20, Qt 6.12 Widgets, the `-testagent` harness (`Test::Runner`, `Test::Wheel`), `crl::profile()`, PowerShell 5.1 for the runs and the summary.

**Spec:** the [animation plan](../animation-plan.md), workstream A0, and the [performance rules](../research-animation.md#performance-rules).

**Depends on:** nothing.

Date: 2026-12-24. Status: written and started the same day. The user asked on
2026-12-24 for the plans to be written and built one after another without
waiting for approval. Written against tdesktop `9eb14c0e8c` and `lib_ui`
`2abcc7fd`.

## Decisions this plan builds on

- 2026-12-24, the user: measure first, performance considered first.
- The display's refresh rate and scale were read from Windows instead of
  asked for: 2560 by 1440 at 120 Hz, scale 100%. "100% and the user's own
  scale" is therefore one scale.
- The installed Lumigram may stay open. It is another program file than
  `out\Release\Lumigram.exe`, and nothing stops or touches it.

## What is measured

One frame is one `QEvent::UpdateRequest` of the main window: Qt paints every
dirty widget and hands the result to Windows.

| Figure | Meaning |
| --- | --- |
| Paint | The time spent inside the widgets' paint events of one frame |
| Frame | The whole `UpdateRequest`: paint, Qt's own work and the hand-over to Windows |
| Gap | The time from the start of one frame to the start of the next, while a transition runs |
| Area | The painted rectangles of one frame, as a share of the window |
| Action | The time the call that starts the transition takes before any frame |
| Tick gap | The time between two ticks of the animation engine |

| Row | Transition | Started by |
| --- | --- | --- |
| `dialog-open`, `dialog-close` | A small box over the window | `Window::SessionController::show` with an inform box, `hideLayer` |
| `settings-open`, `settings-close` | The settings layer | `showSettings`, `hideLayer` |
| `section-forward`, `section-back` | A screen change in the chat column | `showPeerHistory` with `Way::Forward`, `showBackFromStack` |
| `bar-open`, `bar-close` | A section that unfolds in settings | The tallest `Ui::SlideWrap` of the notification settings, `toggle` |
| `glide` | The selected chat changes | `showPeerHistory` with `Way::ClearStack` |
| `tab` | Another folder tab above the chat list | `setActiveChatsFilter` |
| `list-scroll` | The chat list scrolls | 30 wheel notches, one every 33 ms |
| `chat-scroll` | A chat scrolls | 30 wheel notches, one every 33 ms |

Each row runs five times in one launch; the first time is a warm-up and is
left out. Each launch is one of four setups: transparency on or off, and the
window at 1280 by 800 or maximized. Every setup is launched twice, to see how
far two launches differ.

## Rules fixed before measuring

So that the figures are not read to fit a wish:

- **The budget.** The record states the 95th percentile of Paint and of
  Frame minus Paint (the hand-over) for the small-area rows: `glide`, `tab`,
  `bar-open` and `bar-close`. A display at 120 Hz leaves 8.3 ms a frame. The
  budget for the paint of one new animated frame is the smaller of 4 ms and
  8.3 ms minus the hand-over's 95th percentile, taken with transparency on at
  1280 by 800. If today's small-area rows already cost more than that, the
  budget is "no more than today's 95th percentile of the same area".
- **The timer question.** Frames count as uneven when more than 5% of the
  Gaps of a row are longer than 12.5 ms (one and a half refresh periods)
  while that row's Frame 95th percentile is under 8.3 ms, which rules out
  cost as the reason. An uneven row is a finding for a separate decision;
  this plan changes no timer.
- **Two launches that differ.** If a row's median Paint differs by more than
  25% and more than 0.3 ms between the two launches of a setup, the setup is
  launched a third time and the record shows the range.

## Changes while building

Made on 2026-12-24 without the user, who asked for the work to go on without
approvals. The tasks below are kept as written.

- **The measurement ran in the Debug build, not in Release.** Task 1's
  Release build compiled and then failed to link: the dependencies in
  `..\Libraries\win64` were prepared with `skip-release` and hold only Debug
  libraries (Qt, OpenSSL, libavif and others). Rebuilding dependencies waits
  for the user's request, so it was not done. `out` was configured back to
  Debug only with the harness option off. Debug figures are several times
  higher than Release ones and are good for comparing a change with what was
  there before, in the same build. They do not give the budget: it stays the
  provisional 4 ms until a Release run.
- **Two spinners are hidden.** A session that cannot connect animates a
  spinner in the chat's top bar and a mark at the bottom left for ever, which
  repainted on every tick and hid the transitions' own frames. The scenario
  hides the chat's top bar and the mark, and checks that nothing paints while
  the window rests, before the rows, in settings and after the last row.
- **Settings are closed with `hideSettingsAndLayer`.** `hideLayer` closes a
  box and leaves settings open. Each row now fails if a layer is shown where
  the row does not need one.
- **A repetition needs one frame, not three.** Some of today's transitions
  have no frames in between.

## Global Constraints

- All [ground rules](README.md#ground-rules), the polish plan's
  [global constraints](../polish-plan.md#global-constraints) and the
  animation plan's [added lines](../animation-plan.md#global-constraints).
- **Release is built only to measure**, with `DESKTOP_APP_ENABLE_LTO` off
  (it is not in `out\CMakeCache.txt`, and its default without a special
  target is off) and `TDESKTOP_RELEASE_TEST_HARNESS` on. The Debug build and
  its output are not touched.
- **No product file changes.** The scenario replaces
  `Telegram\SourceFiles\test\test_scenario.cpp` only for the build and is
  restored with `git checkout` right after; `git status` shows no source
  change at the end of every task.
- Every configure and build runs `workspace.py build-wait` first.
- Tools, logs and captures live in the ignored `.ai\a0`.
- Animations run at real speed: `anim::SlowMultiplier()` is 1 and
  `anim::Disabled()` is false. Each row checks both.
- The scenario stays offline (a dead proxy) and calls
  `Core::App().closeWindow` before it deletes its window.
- Nothing is pushed. Commits are local, on `dev`, as in the earlier plans.

## Review Focus

Conditions the scenario does not prove and that can spoil the figures:

- **The window is not really painted.** A locked screen, a sleeping display
  or a minimized window gives fast, meaningless frames. Each launch logs the
  window's exposed, minimized and active state and whether the console is
  locked, and a locked or unexposed launch is thrown away.
- **The observer costs time.** `-testagent` turns on debug logging and a
  ping thread, and the filter sends each paint event a second time through
  the application. The record names this; the figures are upper bounds.
- **Made-up chats are light.** No photos, stickers or videos. The record
  says so in its limits.
- **Something else uses the machine.** The installed Lumigram and anything
  the user left open share the processor and the graphics card. Two launches
  per setup show the spread.
- **Paint time is not the time on the display.** Windows composes the frame
  after the hand-over; a Gap is the rhythm of painting, not of what the
  display showed.

---

## File structure

| Path | Responsibility |
| --- | --- |
| `.ai\a0\configure-harness.cmd` | Configures `out` with Debug and Release and the harness `ON` or `OFF` |
| `.ai\a0\build-release.cmd` | Builds the `Telegram` target in Release |
| `.ai\a0\scenario-baseline.cpp` | The scenario: the frame meter, the made-up session, the twelve rows |
| `.ai\a0\build-scenario.sh` | Puts the scenario in place, builds Release, restores the empty scenario |
| `.ai\a0\run.ps1` | Launches the setups and collects each launch's log |
| `.ai\a0\summary.ps1` | Reads the logs and prints the record's tables |
| `docs\ui-modernization\checks\animation-baseline.md` | The record |

## Task 1: A Release build with the harness

**Files:**
- Create: `.ai\a0\configure-harness.cmd`, `.ai\a0\build-release.cmd`

**Interfaces:**
- Produces: `out\Release\Lumigram.exe` built with
  `TDESKTOP_RELEASE_TEST_HARNESS`, which Task 2 relinks with the scenario.

- [ ] **Step 1: Write the two scripts**

Both set the Visual Studio 14.44 x64 environment as `.ai\setup\build-release.cmd`
does and run `python .agents\skills\process-inbox\scripts\workspace.py build-wait`
before their one `cmake` line:

```
cmake -S . -B out "-DCMAKE_CONFIGURATION_TYPES=Debug;Release" -DTDESKTOP_RELEASE_TEST_HARNESS=%1
cmake --build out --config Release --target Telegram --parallel
```

- [ ] **Step 2: Configure with the harness on**

Run: `cmd /c ".ai\a0\configure-harness.cmd ON > .ai\a0\configure-on.log 2>&1"`
Expected: exit code 0, and `out\CMakeCache.txt` reads
`CMAKE_CONFIGURATION_TYPES:UNINITIALIZED=Debug;Release` and
`TDESKTOP_RELEASE_TEST_HARNESS:BOOL=ON`, with no `DESKTOP_APP_ENABLE_LTO` line
that says `ON`.

- [ ] **Step 3: Build Release**

Run: `cmd /c ".ai\a0\build-release.cmd > .ai\a0\build-release-base.log 2>&1"`
in the background; it rebuilds every Telegram object.
Expected: exit code 0 and a new `out\Release\Lumigram.exe`. A failure for
lack of memory (`C1060`, `C1076`, `C3859`, `LNK1102`) is not a result: wait
two to five minutes and run the same line again.

## Task 2: The measuring scenario

**Files:**
- Create: `.ai\a0\scenario-baseline.cpp`, `.ai\a0\build-scenario.sh`,
  `.ai\a0\run.ps1`

**Interfaces:**
- Consumes: Task 1's build tree.
- Produces: per launch, in its evidence folder, `test_log.txt` with one
  `A0ROW` line per row and `frames.csv` with one line per frame. Task 3's
  summary reads both.

```
A0ROW <row> reps=<n> frames=<n> paint=<median>/<p95>/<max> frame=<median>/<p95>/<max> gap=<median>/<p95>/<max> late=<percent> area=<percent> action=<median>/<max> tick=<median>/<p95>/<max>
A0ENV material=<0|1> size=<w>x<h> dpr=<n> exposed=<0|1> minimized=<0|1> active=<0|1> locked=<0|1> refresh=<Hz>
frames.csv: row,rep,index,start_us,paint_us,frame_us,paints,area_px
```

Times in the `A0ROW` line are milliseconds with two decimals; `late` is the
share of Gaps over 12.5 ms; `area` is the median painted share of the window.

- [ ] **Step 1: Write the frame meter**

A `QObject` with `eventFilter`, installed on the application object, in the
scenario file. The whole file is inside
`#if defined _DEBUG || defined TDESKTOP_RELEASE_TEST_HARNESS`.

```cpp
struct Frame {
	crl::profile_time start = 0; // since the row's action, microseconds
	crl::profile_time paint = 0;
	crl::profile_time total = 0;
	int paints = 0;
	int64 area = 0;
};
class Meter final : public QObject {
public:
	void watch(not_null<QWidget*> window);
	void begin(); // clears and starts collecting; stamps the action's start
	[[nodiscard]] std::vector<Frame> end();
	bool eventFilter(QObject *object, QEvent *event) override;
};
```

For an `UpdateRequest` whose receiver is the watched window or its
`windowHandle()`, and for each `Paint` inside it, the filter stamps
`crl::profile()`, sends the same event on with `QCoreApplication::sendEvent`,
stamps again and returns `true`. A member holds the event being sent on, so
the filter lets its own second pass through, and a paint event raised inside
another paint event is not counted twice. A probe `Ui::Animations::Basic`
that always asks to continue stamps each engine tick between `begin()` and
`end()`.

- [ ] **Step 2: Write the made-up session**

As the scenario of the [V3 motion](2026-12-23-polish-motion.md) built it: a
Socks5 proxy at `127.0.0.1:9`, an account in the test environment with a
session for user `999007`, the Soft Panels layout on, the day theme. Its
content: 80 people with one message each for the chat list, three folders,
and one person with 400 local messages of one to six lines, every other one
outgoing. The window is shown on the desktop, raised and activated, at
1280 by 800 or maximized by `A0_SIZE` (`1280` or `max`). Transparency is set
in a first `prepare` launch (`A0_MODE=prepare`, `A0_MATERIAL=0|1`) that saves
the setting and quits, as the V3 scenario did.

- [ ] **Step 3: Write the rows**

One helper runs a row: for each of five repetitions it checks
`!anim::Disabled()` and `anim::SlowMultiplier() == 1`, calls `begin()`, runs
the action, waits the row's time (400 ms for the timed transitions, 1300 ms
for the two scrolls), calls `end()`, then runs the row's undo and waits
300 ms. Repetition 1 is written to `frames.csv` with `rep=0` and left out of
the `A0ROW` line. The scroll rows post one `Test::Wheel` notch every 33 ms
from a `base::Timer`, 30 in all, down in odd repetitions and up in even ones.

Checks, each a `Test::Check` row:

- the window is exposed, not minimized, and the console is not locked;
- every row has at least three frames in each counted repetition;
- in every frame Paint is not longer than Frame.

- [ ] **Step 4: Write the build and run scripts**

`build-scenario.sh <name>` copies the scenario over
`Telegram/SourceFiles/test/test_scenario.cpp`, touches it, runs
`.ai\a0\build-release.cmd` into `.ai\a0\build-<name>.log`, restores the file
with `git checkout`, touches it again and prints the compiler errors.
`run.ps1 -Name <pass>` refuses to start while `out\Release\Lumigram.exe`
runs, then for each setup starts a `prepare` launch and a measuring launch
with a fresh working folder under `.ai\a0\fixtures`, the evidence folder
`.ai\a0\captures\<pass>-<material>-<size>`, `TDESKTOP_TEST_SCALE=100` and a
watchdog of 300 s, one launch at a time, and prints each launch's pass and
fail counts.

- [ ] **Step 5: Build with the scenario**

Run: `bash .ai/a0/build-scenario.sh scenario`
Expected: `build=0`; the log shows `test_scenario.cpp` compiled;
`git status --short Telegram` prints nothing.

- [ ] **Step 6: One launch as a smoke test**

Run: `powershell -File .ai\a0\run.ps1 -Name smoke -Materials 1 -Sizes 1280`
Expected: `SCENARIO_RESULT: PASS`, twelve `A0ROW` lines, an `A0ENV` line with
`exposed=1 minimized=0 locked=0`, and no `TEST_RESULT: FAIL`. A row with
fewer than three frames means its action did not animate: fix the action,
not the check.

## Task 3: The runs and their summary

**Files:**
- Create: `.ai\a0\summary.ps1`

**Interfaces:**
- Consumes: the `A0ROW` and `A0ENV` lines and `frames.csv` of Task 2.
- Produces: the tables Task 4 pastes into the record.

- [ ] **Step 1: Write the summary**

`summary.ps1 -Names a,b` prints, per setup, a Markdown table with one line
per row and the columns Frames, Paint (median, 95th percentile, maximum),
Frame (the same three), Gap (the same three), Late, Area and Action; both
launches side by side for Paint's median; then the hand-over's 95th
percentile for the four small-area rows, computed from `frames.csv` as
`frame_us - paint_us`, and the budget by the rule above.

- [ ] **Step 2: Run every setup twice**

Run: `powershell -File .ai\a0\run.ps1 -Name a` and then the same with
`-Name b`.
Expected: eight measuring launches, each `SCENARIO_RESULT: PASS` with
`locked=0 exposed=1`.

- [ ] **Step 3: Summarize and apply the three rules**

Run: `powershell -File .ai\a0\summary.ps1 -Names a,b`
Expected: four tables with twelve lines each. Launch a third pass `c` for
any setup the "two launches that differ" rule names.

## Task 4: The record

**Files:**
- Create: `docs\ui-modernization\checks\animation-baseline.md`
- Modify: `docs\ui-modernization\animation-plan.md` (the budget line under
  "Open, with what this plan assumes", the Tracking row),
  `docs\ui-modernization\plans\README.md` (the A0 line),
  `docs\ui-modernization\checks\README.md` and
  `docs\ui-modernization\README.md` if they list records

- [ ] **Step 1: Write the record**

Sections: what was measured and how; the machine (processor, graphics card,
display, Windows build, scale); the four tables; the budget with its
arithmetic; the timer finding with its counts; what the figures do not show
(the five lines of Review Focus as they turned out); how to run it again.

- [ ] **Step 2: Update the animation plan and the plans index**

The budget line names the measured figure in place of "4 ms ... until A0".
The Tracking row for A0 reads "Done" with a link to this plan and the
record. The plans index links this plan.

- [ ] **Step 3: Leave the tree as it was found**

Run: `git status --short Telegram` — expected: nothing.
The harness option stays on while the later animation workstreams still
measure in this session, and the record says so; it is switched off with
`.ai\a0\configure-harness.cmd OFF` when the last of them has measured.

- [ ] **Step 4: Commit the documents**

```
git add docs/ui-modernization
git commit -m "Recorded the animation plan and its baseline. [skip ci]"
```

## Not in this plan

- Any change to the animation timer, whatever the timer finding says.
- Real chats with media, a second display, battery power and other refresh
  rates. They need the user.
- A harness helper. The meter stays in the disposable scenario until a
  second workstream needs it unchanged.
