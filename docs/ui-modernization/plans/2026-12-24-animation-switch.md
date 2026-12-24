# Advanced Animations Switch and Shared Spring Implementation Plan (A1)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (used for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add the "Advanced animations" switch, one answer to "is Advanced on" that the app and the toolkit share, and a spring that later workstreams move things with. Nothing in the app moves differently yet.

**Architecture:** The toolkit gets one new file, `ui/effects/soft_motion`, with the pushed answer, its change stream, the spring's arithmetic and a small animated spring. The app gets `window/window_motion`: a named preference, a pure function that combines it with the layout, the off state and Windows' "Animation effects", and the push into the toolkit. A switch row in the "Battery and Animations" box sets the preference.

**Tech Stack:** C++20, Qt 6.12 Widgets, `lib_ui` fork branch `soft-panels`, `Ui::Animations::Basic`, `rpl`, the `test_window_material` unit test program, a disposable `-testagent` scenario with `Test::RunClockedFrames`.

**Spec:** the [animation plan](../animation-plan.md), workstream A1, and [the toggle](../research-animation.md#the-toggle).

**Visual reference:** none for movement; the row is a second switch like "Save Power on Low Battery" in the same box.

**Depends on:** nothing. It does not wait for the [baseline](2026-12-24-animation-baseline.md).

Date: 2026-12-24. Status: done the same day ([record](../checks/animation-switch.md));
the look waits for the user. The user asked for the plans to be built one
after another without waiting for approval. What changed while building is
in the record.
Written against tdesktop `9eb14c0e8c` and `lib_ui` `2abcc7fd`.

## Decisions this plan builds on

All are the animation plan's "plan assumes" entries, still open for the user:

- "Advanced animations" is on at first.
- It survives signing out of the last account.
- The row is in the "Battery and Animations" box, under the checkboxes, and
  is shown only with the Soft Panels layout.
- Windows' "Animation effects" off turns Advanced off and leaves today's
  animations to the app's own switch.
- No bounce: the spring never passes its target.

## What the user will see

| Where | What |
| --- | --- |
| Settings > Advanced > Battery and Animations, with the Soft Panels layout | A switch "Advanced animations" under the checkboxes, on at first, with one line of explanation. It is saved with Save, like the rest of the box |
| The same box while "Interface animations" is unchecked, or while battery saving forces everything off | The switch shows a lock and cannot be changed |
| The same box with the layout off | No switch |
| Anywhere else | Nothing. No movement changes in this plan |

## Values

| Value | Constant | Where |
| --- | --- | --- |
| Critically damped, 28 radians a second | `Ui::kSpringResponse` | The [try-it page](../animation-references/README.md#how-it-is-drawn) |
| A late frame counts for 20 ms at most | `kSpringMaxStep` | `Ui::SelectionGlide`'s `kMaxStep` |
| The spring lands after 1000 ms at the latest | `kSpringMaxDuration` | `ElasticScroll`'s `kRubberBandMaxReturnDuration` |
| Arrived within 0.5 of its unit (a pixel) | `Spring`'s `precision` | This plan |

## Differences from the animation plan

- **The spring's arithmetic is the exact solution, not `ElasticScroll`'s
  formula with its amplitude.** `ElasticScroll` scales its starting speed by
  0.31 and its decay by a period, tuned for a rubber band. A critically
  damped spring stepped exactly gives the same result at any frame rate and
  needs neither value.
- **"Never passes its target" limits the speed at a new target.** A spring
  that keeps a high speed toward a target close ahead would pass it. The
  speed toward the target is limited to the response times the distance,
  which is the fastest approach that does not pass. Away from the target the
  speed is kept as it is.
- **The Windows setting changing while the app runs is not tested here.**
  Flipping it would change the user's system. The read at start is compared
  with what Windows reports, the handler is one call, and the row stays open
  in the record for the user.
- **The spring's class is tested in the app, its arithmetic in the unit
  tests.** The unit test program has no animation manager.

## Global Constraints

- All [ground rules](README.md#ground-rules), the polish plan's
  [global constraints](../polish-plan.md#global-constraints) and the
  animation plan's [added lines](../animation-plan.md#global-constraints).
- **One question.** Code asks `Ui::AdvancedMotion()`. Nothing else reads the
  preference, `anim::Disabled()` together with the layout, or the Windows
  setting to decide about new movement.
- **The setting is the named preference `advanced_animations`**, never a
  field of the settings stream and never a `PowerSaving` flag.
- **Toolkit changes are one new file.** No existing `lib_ui` source changes
  except the two lines of `CMakeLists.txt`.
- No comments in product code beyond the root guide's allowance.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.
- `lib_ui` is committed in the fork before the app's pin. Nothing is pushed.
  No attribution trailers.

## Review Focus

- **Battery saver or "Interface animations" flips while a spring runs.** It
  must land on its target at the next tick, not stay halfway.
- **A spring given the same target, or a target while it is not Advanced.**
  It must be at the target at once and fire no endless ticks.
- **A profile without an account.** `resetOnLastLogout` runs on every start
  there; the preference must still be read as stored.
- **A device without a battery.** The box then has no "Save Power on Low
  Battery" row; the new row must not depend on it.
- **Remote sessions.** Windows reports animations off there; the answer must
  follow the read, with no cached "true".

---

## File structure

| Path (under `Telegram/`) | Responsibility |
| --- | --- |
| `lib_ui/ui/effects/soft_motion.h`, `.cpp` (new) | `Ui::AdvancedMotion` and its stream; `Ui::SpringValue`, `Ui::SpringStep`, `Ui::Spring` |
| `lib_ui/CMakeLists.txt` | The two new files |
| `SourceFiles/window/window_motion_policy.h` (new) | `Window::Motion::Environment` and the pure `AdvancedAllowed` |
| `SourceFiles/window/window_motion.h`, `.cpp` (new) | The preference, `Initialize`, `Refresh`, the push into the toolkit |
| `SourceFiles/platform/win/window_material_win.h`, `.cpp` | `Platform::Material::SystemAnimationsEnabled()` |
| `SourceFiles/platform/win/integration_win.cpp` | `Window::Motion::Refresh()` on `WM_SETTINGCHANGE` |
| `SourceFiles/window/window_material.cpp` | `Motion::Initialize()` after `SoftPanels::Initialize()` |
| `SourceFiles/core/core_settings.cpp` | `advanced_animations` in `kKeptOnLastLogout` |
| `SourceFiles/settings/settings_power_saving.cpp`, `Resources/langs/lang.strings` | The row and its two texts |
| `CMakeLists.txt` | The three new app files |
| `SourceFiles/tests/test_window_material.cpp` | Unit tests |
| `docs/ui-modernization/DESIGN.md`, `architecture.md`, `checks/animation-switch.md` | The motion section, the hook and setting rows, the record |

## Task 1: The toolkit's answer and the spring

**Files:**
- Create: `Telegram/lib_ui/ui/effects/soft_motion.h`, `soft_motion.cpp`
- Modify: `Telegram/lib_ui/CMakeLists.txt` (after `ui/effects/slide_animation.h`)
- Test: `Telegram/SourceFiles/tests/test_window_material.cpp`

**Interfaces:**
- Produces, in namespace `Ui`:

```cpp
void SetAdvancedMotion(bool enabled);
[[nodiscard]] bool AdvancedMotion();
[[nodiscard]] rpl::producer<bool> AdvancedMotionValue();

inline constexpr auto kSpringResponse = 28.;

struct SpringValue {
	float64 value = 0.;
	float64 velocity = 0.;
	float64 target = 0.;

	void retarget(float64 to, float64 response = kSpringResponse);
	void advance(float64 seconds, float64 response = kSpringResponse);
	[[nodiscard]] bool settled(
		float64 precision,
		float64 response = kSpringResponse) const;
};

[[nodiscard]] float64 SpringStep(crl::time elapsed);

class Spring final {
public:
	explicit Spring(
		Fn<void()> updated,
		float64 response = kSpringResponse,
		float64 precision = 0.5);

	void set(float64 value);
	void moveTo(float64 target);
	void finish();

	[[nodiscard]] float64 value() const;
	[[nodiscard]] float64 target() const;
	[[nodiscard]] bool animating() const;
};
```

`velocity` is per second. `AdvancedMotion()` is false until set.
`AdvancedMotionValue()` starts with the current value and skips repeats.

- [ ] **Step 1: Write the failing tests**

In `test_window_material.cpp`, with `#include "ui/effects/soft_motion.h"`,
called from `main` after `TestSelectionGlideRect()`:

```cpp
void TestAdvancedMotion() {
	auto seen = std::vector<bool>();
	auto lifetime = rpl::lifetime();
	Ui::AdvancedMotionValue() | rpl::on_next([&](bool value) {
		seen.push_back(value);
	}, lifetime);
	Check(!Ui::AdvancedMotion(), "advanced motion is off until set");
	Ui::SetAdvancedMotion(true);
	Ui::SetAdvancedMotion(true);
	Check(Ui::AdvancedMotion(), "advanced motion follows the push");
	Ui::SetAdvancedMotion(false);
	Check(seen == std::vector<bool>{ false, true, false },
		"advanced motion reports each change once");
}

void TestSpringValue() {
	const auto step = 0.008;
	auto spring = Ui::SpringValue();
	spring.retarget(100.);
	auto last = 0.;
	auto passed = false;
	auto backwards = false;
	auto settledAt = -1.;
	for (auto i = 1; i <= 125; ++i) {
		spring.advance(step);
		passed = passed || (spring.value > 100.);
		backwards = backwards || (spring.value < last);
		last = spring.value;
		if (settledAt < 0. && spring.settled(0.5)) {
			settledAt = i * step;
		}
	}
	Check(!passed, "spring does not pass its target");
	Check(!backwards, "spring from rest only moves forward");
	Check(settledAt > 0.15 && settledAt < 0.4,
		"spring arrives in a bounded time");

	auto once = Ui::SpringValue();
	auto twice = Ui::SpringValue();
	once.retarget(100.);
	twice.retarget(100.);
	once.advance(0.016);
	twice.advance(0.008);
	twice.advance(0.008);
	Check(std::abs(once.value - twice.value) < 1e-9
		&& std::abs(once.velocity - twice.velocity) < 1e-7,
		"spring is the same at any frame rate");

	auto turned = Ui::SpringValue();
	turned.retarget(100.);
	for (auto i = 0; i != 5; ++i) {
		turned.advance(step);
	}
	const auto value = turned.value;
	const auto speed = turned.velocity;
	turned.retarget(300.);
	Check(speed > 0. && turned.value == value && turned.velocity == speed,
		"a farther target keeps place and speed");
	turned.retarget(0.);
	Check(turned.velocity == speed, "a target behind keeps the speed");
	auto low = turned.value;
	for (auto i = 0; i != 125; ++i) {
		turned.advance(step);
		low = std::min(low, turned.value);
	}
	Check(low >= 0. && turned.settled(0.5),
		"turning back arrives without passing");

	auto close = Ui::SpringValue();
	close.retarget(100.);
	for (auto i = 0; i != 5; ++i) {
		close.advance(step);
	}
	const auto near = close.value + 1.;
	close.retarget(near);
	Check(close.velocity > 0.
		&& close.velocity <= Ui::kSpringResponse * 1. + 1e-9,
		"a close target limits the speed toward it");
	auto high = close.value;
	for (auto i = 0; i != 125; ++i) {
		close.advance(step);
		high = std::max(high, close.value);
	}
	Check(high <= near, "a close target is not passed");

	auto still = Ui::SpringValue{ .value = 40., .target = 40. };
	still.retarget(40.);
	Check(still.settled(0.5), "the same target is settled at once");

	Check(Ui::SpringStep(500) == Ui::SpringStep(20)
		&& std::abs(Ui::SpringStep(20) - 0.02) < 1e-12
		&& Ui::SpringStep(-5) == 0.
		&& std::abs(Ui::SpringStep(8) - 0.008) < 1e-12,
		"a late frame counts for 20 ms");
}
```

- [ ] **Step 2: Run the tests to see them fail**

Run: `cmd /c ".ai\motion\build-unit.cmd > .ai\a1\unit-red.log 2>&1"`
Expected: the build fails with `cannot open include file:
'ui/effects/soft_motion.h'`.

- [ ] **Step 3: Write `soft_motion.h` and `soft_motion.cpp`**

The answer is a file-level `rpl::variable<bool>`, as `AnimationsDisabled` is
in `animation_value.cpp`. The spring's arithmetic, with `x = value - target`,
`v = velocity` and `w = response`:

```cpp
void SpringValue::retarget(float64 to, float64 response) {
	target = to;
	const auto x = value - target;
	const auto limit = response * std::abs(x);
	if (x == 0.) {
		velocity = 0.;
	} else if ((x > 0.) ? (velocity < -limit) : (velocity > limit)) {
		velocity = (x > 0.) ? -limit : limit;
	}
}

void SpringValue::advance(float64 seconds, float64 response) {
	const auto x = value - target;
	const auto c = velocity + response * x;
	const auto decay = std::exp(-response * seconds);
	const auto next = (x + c * seconds) * decay;
	velocity = (c - response * (x + c * seconds)) * decay;
	value = ((x > 0.) == (next > 0.)) ? (target + next) : target;
	if (value == target) {
		velocity = 0.;
	}
}

bool SpringValue::settled(float64 precision, float64 response) const {
	return (std::abs(value - target) < precision)
		&& (std::abs(velocity) < precision * response);
}
```

`SpringStep(elapsed)` is `std::clamp(elapsed, 0, kSpringMaxStep) / 1000.`
divided by `anim::SlowMultiplier()`.

`Spring` holds a `SpringValue`, an `Animations::Basic`, the time of the last
tick and the time of the last `moveTo`. `moveTo` retargets; when
`!AdvancedMotion()` or the value is already settled it calls `finish()`,
otherwise it stamps both times and starts the animation if it is not
running. Each tick advances by `SpringStep(now - last)`, then lands
(`value = target`, `velocity = 0`, stop) when the value is settled, when
`!AdvancedMotion()`, or when `kSpringMaxDuration * anim::SlowMultiplier()`
passed since the last `moveTo`; it calls `updated` once per tick. `set`
stops and places the value with no callback. `finish` lands and calls
`updated` only if the value changed or it was animating.

- [ ] **Step 4: Run the tests to see them pass**

Run: `cmd /c ".ai\motion\build-unit.cmd > .ai\a1\unit-green.log 2>&1"` and
then `out\Debug\test_window_material.exe`
Expected: the last line reads `failures: 0`.

- [ ] **Step 5: Commit in the fork**

```
git -C Telegram/lib_ui add ui/effects/soft_motion.h ui/effects/soft_motion.cpp CMakeLists.txt
git -C Telegram/lib_ui -c user.name=... -c user.email=... commit -m "Added the advanced motion answer and a spring."
```

with the name and address of the fork's last commit. The app's commit with
the tests follows in Task 2, together with the new pin.

## Task 2: The level, the preference and the Windows setting

**Files:**
- Create: `Telegram/SourceFiles/window/window_motion_policy.h`,
  `window_motion.h`, `window_motion.cpp`
- Modify: `Telegram/CMakeLists.txt` (after `window/window_material_policy.h`),
  `SourceFiles/window/window_material.cpp`,
  `SourceFiles/platform/win/window_material_win.h`, `.cpp`,
  `SourceFiles/platform/win/integration_win.cpp`,
  `SourceFiles/core/core_settings.cpp`
- Test: `Telegram/SourceFiles/tests/test_window_material.cpp`

**Interfaces:**
- Consumes: `Ui::SetAdvancedMotion(bool)` from Task 1.
- Produces:

```cpp
namespace Window::Motion {

struct Environment {
	bool setting = true;
	bool softPanels = false;
	bool animationsDisabled = false;
	bool systemAnimations = true;
};
[[nodiscard]] constexpr bool AdvancedAllowed(const Environment &environment);

[[nodiscard]] bool AdvancedSettingAvailable();
[[nodiscard]] bool AdvancedSettingEnabled();
void SetAdvancedSettingEnabled(bool enabled);
void Initialize();
void Refresh();

} // namespace Window::Motion

namespace Platform::Material {
[[nodiscard]] bool SystemAnimationsEnabled();
}
```

- [ ] **Step 1: Write the failing test**

```cpp
void TestAdvancedAllowed() {
	using Window::Motion::AdvancedAllowed;
	for (auto i = 0; i != 16; ++i) {
		const auto environment = Window::Motion::Environment{
			.setting = (i & 1) != 0,
			.softPanels = (i & 2) != 0,
			.animationsDisabled = (i & 4) != 0,
			.systemAnimations = (i & 8) != 0,
		};
		Check(AdvancedAllowed(environment) == (i == 11),
			"advanced needs the setting, the layout, animations and Windows");
	}
	Check(!AdvancedAllowed({}), "advanced is off without the layout");
}
```

- [ ] **Step 2: Run it to see it fail**

Run: `cmd /c ".ai\motion\build-unit.cmd > .ai\a1\unit-red2.log 2>&1"`
Expected: the build fails with `cannot open include file:
'window/window_motion_policy.h'`.

- [ ] **Step 3: Write the policy header and make the test pass**

`AdvancedAllowed` is the conjunction of `setting`, `softPanels`,
`!animationsDisabled` and `systemAnimations`.

Run the unit build and `out\Debug\test_window_material.exe`.
Expected: `failures: 0`.

- [ ] **Step 4: Write `window_motion.cpp` and the platform read**

- `AdvancedSettingAvailable()` is `Ui::Material::SoftPanels()`.
- `AdvancedSettingEnabled()` reads the preference `advanced_animations`
  with the default `true`; the setter writes it, calls
  `Core::App().saveSettingsDelayed()` and pushes.
- `Initialize()` runs once: it reads the Windows setting, then subscribes to
  `anim::Disables()` in a file-level `rpl::lifetime`, pushing on every
  value. `Refresh()` reads the Windows setting again and pushes; before
  `Initialize()` it does nothing.
- The push is `Ui::SetAdvancedMotion(AdvancedAllowed({...}))` with the
  preference, `Ui::Material::SoftPanels()`, `anim::Disabled()` and the read.
- `Platform::Material::SystemAnimationsEnabled()` calls
  `SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &value, 0)` and
  returns true when the call fails. Off Windows the read is `true`, behind
  `#ifdef Q_OS_WIN` as `SettingAvailable()` in `window_material.cpp` is.
- `Capable()` in `window_material.cpp` calls `Motion::Initialize()` right
  after `SoftPanels::Initialize()`.
- `WindowsIntegration::processEvent` calls `Window::Motion::Refresh()` after
  `Window::Material::Refresh()` under `WM_SETTINGCHANGE`.
- `kKeptOnLastLogout` becomes an array of seven with
  `"advanced_animations"` after `"popup_material"`.

- [ ] **Step 5: Build the app**

Run: `cmd /c ".ai\v1\build-full.cmd > .ai\a1\build-task2.log 2>&1"`
Expected: exit code 0.

- [ ] **Step 6: Commit**

```
git add Telegram/lib_ui Telegram/CMakeLists.txt Telegram/SourceFiles/window Telegram/SourceFiles/platform/win Telegram/SourceFiles/core/core_settings.cpp Telegram/SourceFiles/tests/test_window_material.cpp
git commit -m "Added the advanced animations level and its preference."
```

## Task 3: The switch row

**Files:**
- Modify: `Telegram/SourceFiles/settings/settings_power_saving.cpp`,
  `Telegram/Resources/langs/lang.strings` (after `lng_settings_power_ui`)

**Interfaces:**
- Consumes: `Window::Motion::AdvancedSettingAvailable()`,
  `AdvancedSettingEnabled()`, `SetAdvancedSettingEnabled(bool)`.

- [ ] **Step 1: Add the texts**

```
"lng_settings_power_advanced" = "Advanced animations";
"lng_settings_power_advanced_about" = "Smoother movement in the interface. It turns off together with interface animations, in a battery saving mode and when animation effects are off in Windows.";
```

- [ ] **Step 2: Add the row to `Settings::PowerSavingBox`**

Right after `box->addRow(std::move(checkboxes), ...)`, only when
`AdvancedSettingAvailable()`: a skip, a divider, a skip, a
`Ui::SettingsButton` with `st::powerSavingButtonNoIcon` toggled on
`rpl::single(AdvancedSettingEnabled())`, a skip and the about text as a
divider text, built as the "Save Power on Low Battery" row is. The row is
locked with `setToggleLocked` while the checked flags from `changes` lack
`PowerSaving::kAnimations` or while `state->forceDisabledMessage` is not
empty. Save calls `SetAdvancedSettingEnabled(row->toggled())` when the row
exists.

- [ ] **Step 3: Build the app**

Run: `cmd /c ".ai\v1\build-full.cmd > .ai\a1\build-task3.log 2>&1"`
Expected: exit code 0.

- [ ] **Step 4: Commit**

```
git add Telegram/SourceFiles/settings/settings_power_saving.cpp Telegram/Resources/langs/lang.strings
git commit -m "Added the advanced animations switch."
```

## Task 4: Checks in the app, and the record

**Files:**
- Create: `.ai\a1\scenario-switch.cpp`, `.ai\a1\build-scenario.sh`,
  `.ai\a1\run.ps1` (ignored), `docs\ui-modernization\checks\animation-switch.md`
- Modify: `docs\ui-modernization\DESIGN.md`, `architecture.md`,
  `animation-plan.md`, `plans\README.md`

- [ ] **Step 1: Write the scenario**

A hidden main window with a made-up offline session, as the V3 scenario
built it, in three launches of one fresh profile per layout:

| Launch | Checks |
| --- | --- |
| `first`, layout on | `Ui::AdvancedMotion()` equals `Platform::Material::SystemAnimationsEnabled()`, and the read equals `A1_SYSTEM`, which the run script reads from Windows. `anim::SetDisabled(true)` turns it off and back. `PowerSaving::SetForceAll(true)` turns it off and back. The box shows one row named "Advanced animations", toggled on; a picture of the box is saved. The row is clicked, Save is clicked: the preference reads off and `Ui::AdvancedMotion()` is false. Settings are saved. |
| `second`, same profile | The preference reads off after a restart of a profile with no account, where `resetOnLastLogout` has run. `Core::App().settings().resetOnLastLogout()` is called once more and it still reads off. It is set on again: `Ui::AdvancedMotion()` follows. |
| `off`, layout off | `AdvancedSettingAvailable()` and `Ui::AdvancedMotion()` are false; the box has no such row. |

In `first`, the spring in the app, with `Test::RunClockedFrames`:

- from 0 to 100, read at 16, 32, 48, 64 and 80 ms: each value lies between
  `Ui::SpringValue` advanced to the frame's two reached bounds, within 0.01
  more than the bounds' own spread;
- then a frame 300 ms later: the value moved on by exactly one 20 ms step;
- `moveTo(300)` halfway: the value right after equals the value right
  before, and the next frame is farther;
- `Ui::SetAdvancedMotion(false)` halfway: at the next tick the value is the
  target and it is not animating;
- left alone for 1200 ms: not animating, the value is exactly the target,
  and the callback count stopped growing;
- `moveTo` its own target at rest: no tick is asked for.

- [ ] **Step 2: Build and run it**

Run: `bash .ai/a1/build-scenario.sh switch` and
`powershell -File .ai\a1\run.ps1 -Name switch`
Expected: three launches with `SCENARIO_RESULT: PASS` and no
`TEST_RESULT: FAIL`.

- [ ] **Step 3: Write the documents**

- `DESIGN.md` gets a "Motion" section before "Checking this list": the
  three levels, the durations and curves in use (the glide, the bars) and
  the spring's four values, each with its constant and file.
- `architecture.md`: one row in the hooks table for the new toolkit file,
  one row in the settings table for `advanced_animations`, the sentence on
  kept prefs corrected to seven, and the Progress and Open decisions tables
  if they list the animation work.
- `checks/animation-switch.md`: what was built, the unit and scenario rows
  with their results, the picture of the box, and what is not verified: the
  Windows setting flipped while the app runs, a device with a battery, a
  remote session, the user's look at the row.
- `animation-plan.md` Tracking and `plans/README.md`: A1's row.

- [ ] **Step 4: Commit the documents**

```
git add docs/ui-modernization
git commit -m "Recorded the advanced animations switch. [skip ci]"
```

## Not in this plan

- Any movement. A2 and later use what this plan adds.
- A spring for rectangles. A3 decides whether the glide needs one or two
  values.
- A change to `anim::Disabled()`, `PowerSaving` or the battery handling.
