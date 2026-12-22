# Buttons Implementation Plan (V8)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels, give buttons 10 px corners, make the sign-in and lock buttons lower and only as wide as their label, give a box's confirming button a tinted fill, and draw the conversation's bottom action as a tinted capsule, all without changing what any button does.

**Architecture:** Three hooks in the `lib_ui` fork, each off until the app sets it: a corner radius that `RoundButton` uses where it falls back to `buttonRadius` today, a tint resolver the app supplies, and two new style fields (`minWidth` on `RoundButton`, a capsule on `FlatButton`). The app computes every tint and its readable label from the active palette with the contrast code it already has, and sets the hooks where it sets the other soft controls. Sizes change through parallel style objects chosen where the style is passed in.

**Tech Stack:** C++20, Qt 6.11 Widgets, forked `lib_ui` (`ui/widgets/buttons.cpp`, `ui/widgets/soft_controls.*`, `ui/layers/box_layer_widget.cpp`), `window/window_material_fills.*`, `window/window_soft_panels.*`, Telegram `.style` files.

**Spec:** the [V8 buttons record](../polish-references/v8-buttons/README.md) and its [sheet](../polish-references/v8-buttons/buttons.html); the [polish plan](../polish-plan.md), workstream 1.

**Visual reference:** [V8 screenshot](../polish-references/v8-buttons/buttons.png): panel A's right column and panel B for the places, panel D for states and contrast, panel E for sizes.

**Depends on:** [shared controls](2026-10-30-shared-controls.md) (`Ui::SoftControls()`, `Ui::ControlFill`), [material fills](2026-10-29-material-fills.md) (`Composite`, `AcrylicRange`, the adjusted `lightButtonFg`), [info and settings](2026-10-29-info-settings.md) (the sign-in and lock cards). All are built.

Date: 2026-12-22. Status: approved by the user on 2026-12-22 and built; see the
[check record](../checks/polish-buttons.md). Written against tdesktop
`0ca6e1aa8a` and `lib_ui` `24fc8fe`. Rechecked against the code the same
day before the start, which added the baseline captures, the centering
subscription in Task 2 and the third solid ground in Task 3.

## Decisions this plan builds on

Confirmed by the user on 2026-12-22: buttons "a bit softer, maybe smaller",
not "big and empty"; option 2 of the sheet with 10 px corners.

Also confirmed that day, with this plan: the corner applies to every button; the
new sizes come first in the places of the sheet's panel A; a box's confirming
button gets the tint.

## Differences from the sheet

Found while reading the code for this plan. Each is this plan's proposal.

- **Four places, not five.** The sheet's "one wide action across a box" was
  drawn from `backgroundConfirm`, which is three stacked buttons in the
  wallpaper's "apply for both" overlay, not a box's single button. The real
  pattern is 13 box styles with `buttonWide`, each holding its own 42 px
  button style. It is left for a follow-up; Task 5 lists the places.
- **Box buttons stay 34 px high.** The sheet has 32. Every box style holds its
  own copy of the button style, so 32 px in boxes means changing each of
  them for 2 px. Boxes get the corner, the tint and the 72 px minimum.
- **A style that sets its own radius keeps it.** 19 of the 120 `RoundButton`
  styles do. Most are badges and pills. Sign-in gets its new style in Task 2;
  the other seven with 6 or 8 px corners stay until their screens are done.
- **A label button keeps the theme's hover fill.** The sheet draws its hover
  as the 14% tint. `lightButtonBgOver` is the theme's own color for that and
  is nearly the same in the default day theme, so it stays.
- **No disabled or focus drawing is added.** `RoundButton` has no disabled
  look today, and the sheet's focus outline was a stand-in. Task 5 records
  what the toolkit shows.
- **The conversation action keeps its upper case.** The sheet drew it in
  mixed case; the app passes the text through `tr::upper`.
- **The label color is the app's own.** The sheet moved labels toward black
  or white in 5% steps (`#11689a` by day). The app uses
  `Ui::EnsureTextContrast`, which keeps the hue. The colors will differ
  slightly; the 4.5:1 result is the same.

## Global Constraints

- All [ground rules](README.md#ground-rules), including the `lib_ui` recheck
  rule, and the polish plan's [global constraints](../polish-plan.md#global-constraints).
- The Debug app is `out\Debug\Lumigram.exe`; its build target is still
  `Telegram`.
- Corner: 10 px, as `softPanelsButtonRadius`. It replaces only the toolkit's
  fallback and is never more than half the button's height.
- `st::buttonRadius` itself stays 4 px: the sign-in steps and the sponsored
  bar use it as an inset.
- Large button (sign-in, lock): 36 px high, the label plus 24 px each side,
  at least 160 px, 14 px semibold, centered where it was.
- Tinted button: the label color at alpha 0.14 in light palettes and 0.20 in
  dark ones; 0.22 and 0.28 while hovered or pressed; at least 72 px wide.
- A tinted button's label reaches 4.5:1 on its hovered tint over every ground
  it can sit on. It is computed from the active palette, never stored.
- Capsule: 32 px high, the label plus 20 px each side, centered in the 46 px
  strip. The whole strip keeps taking the click.
- Filled buttons keep the theme's `activeButtonBg` and `activeButtonFg`.
- With "Use Soft Panels layout" off every hook is unset and every style is
  upstream's.
- Each task's tdesktop commit also updates V8's row in the polish plan's
  [tracking](../polish-plan.md#tracking) table.

## Review Focus

- **A theme whose light button has its own fill.** If `lightButtonBg` is not
  the window or box color, `ControlFill` keeps it, and the button must not
  get a tint on top. Pinned by Task 3 Step 4's rule and Step 6.
- **A translated label wider than the old button.** "Start Messaging" in a
  long-label language must grow the sign-in button past 160 px and stay
  centered, and never be cut. Pinned by Task 2 Step 5.
- **A label that changes between sign-in steps.** The old button had a fixed
  width, so nothing moves it when its label changes. Password to sign-up has
  no cover or visibility change to trigger a layout. Pinned by Task 2 Step 3's
  width subscription; those steps need an account and cannot be run here.
- **A box whose first button is already filled, or is not a `RoundButton`.**
  It must stay as it is. Pinned by Task 3 Step 4's rule and Step 6.
- **The conversation action with no text.** The frozen-account restriction
  builds its strip from an empty `FlatButton` with child labels; no capsule
  may be drawn there. Pinned by Task 4 Step 2's rule and Step 3.
- **Night mode switched while a box is open.** The tint and label follow the
  new palette on the next paint. Pinned by Task 3 Step 6.

---

## File structure

| Path | Task | Responsibility |
| --- | --- | --- |
| `Telegram/lib_ui/ui/widgets/soft_controls.{h,cpp}` | 1, 3 | The radius and tint hooks |
| `Telegram/lib_ui/ui/widgets/buttons.{h,cpp}` | 1 to 4 | `RoundButton` radius, `minWidth` and tint; `FlatButton` capsule |
| `Telegram/lib_ui/ui/widgets/widgets.style` | 2, 3, 4 | `minWidth`, `softButtonMinWidth`, the capsule fields |
| `Telegram/lib_ui/ui/layers/box_layer_widget.cpp` | 3 | Marks a box's first button |
| `Telegram/SourceFiles/window/window_soft_panels.{cpp,style}` | 1, 3 | Sets the hooks; `softPanelsButtonRadius` |
| `Telegram/SourceFiles/window/window_material_fills.{h,cpp}` | 3 | `ComputeButtonTint` |
| `Telegram/SourceFiles/tests/test_window_material.cpp` | 1, 3 | Unit tests |
| `Telegram/SourceFiles/test/test_press_origin.h` | 1 | Its comment names the button's corner |
| `Telegram/SourceFiles/intro/intro.style`, `intro_widget.cpp`, `intro_code.cpp` | 2 | Sign-in button styles and their choice |
| `Telegram/SourceFiles/window/window_lock_widgets.{style,cpp}` | 2 | Lock button style, choice and centering |
| `Telegram/SourceFiles/history/view/history_view_top_bar_widget.cpp`, `Telegram/SourceFiles/settings/settings_common.cpp` | 1 | Two shapes that copy a button's corner |
| `Telegram/SourceFiles/chat_helpers/chat_helpers.style` | 4 | Capsule values on the two soft compose styles |
| `docs/ui-modernization/checks/polish-buttons.md` | 5 | The check record |

---

### Task 1: Corner radius hook

**Files (in the `lib_ui` fork):**
- Modify: `ui/widgets/soft_controls.h`, `ui/widgets/soft_controls.cpp`, `ui/widgets/buttons.cpp`

**Files (tdesktop):**
- Modify: `Telegram/SourceFiles/window/window_soft_panels.style`, `Telegram/SourceFiles/window/window_soft_panels.cpp`
- Modify: `Telegram/SourceFiles/history/view/history_view_top_bar_widget.cpp`, `Telegram/SourceFiles/settings/settings_common.cpp`
- Modify: `Telegram/SourceFiles/test/test_press_origin.h` (comment only)
- Test: `Telegram/SourceFiles/tests/test_window_material.cpp`

**Interfaces:**
- Produces, in `namespace Ui` (fork, `ui/widgets/soft_controls.h`):
  - `[[nodiscard]] int ResolveButtonRadius(int styleRadius, int height, int soft, int fallback);` — pure: `styleRadius` when it is not 0; otherwise `fallback` when `soft` is 0; otherwise the smaller of `soft` and `height / 2`.
  - `void SetSoftButtonRadius(int radius);` — process-wide; 0 by default.
  - `[[nodiscard]] int ButtonRadius(int styleRadius, int height);` — `ResolveButtonRadius` with the set radius and `st::buttonRadius`.
- Produces, in `window/window_soft_panels.style`: `softPanelsButtonRadius: 10px;`

- [ ] **Step 1: Capture the baseline**

Before any edit, build `Telegram` at the current commit and capture the four places with the layout on and with it off, day and night, at 100%: the sign-in start step, a confirming box, the lock screen and the conversation action. Every later "matches captures taken before" compares with these.

Run, per state: `powershell -NoProfile -ExecutionPolicy Bypass -File docs\ui-modernization\tools\Capture-Matrix.ps1 -Plan polish-buttons -State <start|box|lock|action> -Tag before-<on|off>-<day|night>`
Expected: a PNG and a JSON in `%LOCALAPPDATA%\tdesktop-ui-checks\polish-buttons`, the JSON naming the current commit. The lock screen and the conversation action need a signed-in profile; if none can be run here, ask the user for them now, since they cannot be taken after the change, or write "not run" in the record.

- [ ] **Step 2: Write the failing test**

Add to `test_window_material.cpp` and call it from `main()` after `TestControlFill()`:

```cpp
void TestButtonRadius() {
	Check(Ui::ResolveButtonRadius(0, 34, 0, 4) == 4,
		"an unset hook keeps the toolkit radius");
	Check(Ui::ResolveButtonRadius(6, 42, 0, 4) == 6,
		"an unset hook keeps a style radius");
	Check(Ui::ResolveButtonRadius(0, 34, 10, 4) == 10,
		"the soft radius replaces the toolkit radius");
	Check(Ui::ResolveButtonRadius(6, 42, 10, 4) == 6,
		"a style radius wins over the soft radius");
	Check(Ui::ResolveButtonRadius(20, 40, 10, 4) == 20,
		"a pill style stays a pill");
	Check(Ui::ResolveButtonRadius(0, 16, 10, 4) == 8,
		"the soft radius never exceeds half the height");
}
```

- [ ] **Step 3: Build and confirm failure**

Run: `cmd /c .ai\setup\build-target.cmd test_window_material`
Expected: the build fails because `Ui::ResolveButtonRadius` is not declared.

- [ ] **Step 4: Recheck the sites at the pinned commit**

Read the `RoundButton` constructor, `RoundButton::paintEvent` and `RoundButton::prepareRippleMask` in the fork. This plan read them at `24fc8fe`, where `st.radius ? st.radius : st::buttonRadius` appears four times. Name any difference in the fork commit's body.

- [ ] **Step 5: Implement the three functions and use them**

In `RoundButton`, replace each of the four fallbacks with `ButtonRadius(_st.radius, _st.height)`. Leave `SimpleRoundButton` and the style value `buttonRadius` unchanged.

- [ ] **Step 6: Set the hook and follow it in the app**

In `Window::SoftPanels::RefreshSoftControls`, next to `Ui::SetSeparatePanelRadius`, call `Ui::SetSoftButtonRadius` with `st::softPanelsButtonRadius` under `Ui::Material::SoftPanels()` and with 0 otherwise.

Two places copy a button's corner and follow it: the `small` radius of the selection buttons in `TopBarWidget::updateControlsGeometry`, and the `RoundButton` branch of `MaybeFillFromRipple` in `settings_common.cpp`. Each becomes `Ui::ButtonRadius(st.radius, st.height)` for the style it already reads.

In `test_press_origin.h` the fixture comment says the button's mask is rounded by `st::buttonRadius`; name `Ui::ButtonRadius()` there instead. The scenario reads the mask from a grab, so its code does not change.

Leave the other uses of `st::buttonRadius`: the insets in `intro_step.cpp`, `intro_code.cpp`, `intro_password_check.cpp` and `sponsored_message_bar.cpp`, the slider in `star_gift_box.cpp`, the warning in `unconfirmed_auth_denied_box.cpp` and the web tokens in `tgw_theme.cpp`.

- [ ] **Step 7: Run the tests, build and check**

Run: `cmd /c .ai\setup\build-target.cmd test_window_material` then `.\out\Debug\test_window_material.exe; $LASTEXITCODE`
Expected: `failures: 0` and `0`.

Run: `cmd /c .ai\setup\build-target.cmd Telegram`. With Soft Panels on, open a confirming box and hover each button: the hover fill has 10 px corners and the ripple stays inside it. A filled button, such as the sign-in step's, is unchanged for now because its style sets 6 px. Select two messages: the inner corners of the Forward and Delete buttons are 10 px. The theme editor's Save stays a pill. Turn the layout off and restart: corners are 4 px again.

- [ ] **Step 8: Commit in the fork, move the pointer, commit the app**

```bash
git -C Telegram/lib_ui commit -am "Added a soft corner radius for round buttons."
git add Telegram/lib_ui Telegram/SourceFiles/window/window_soft_panels.style Telegram/SourceFiles/window/window_soft_panels.cpp Telegram/SourceFiles/history/view/history_view_top_bar_widget.cpp Telegram/SourceFiles/settings/settings_common.cpp Telegram/SourceFiles/test/test_press_origin.h Telegram/SourceFiles/tests/test_window_material.cpp docs/ui-modernization/polish-plan.md
git commit -m "Rounded buttons to 10 px under Soft Panels. [skip ci]"
```

The fork has no Git identity: pass the root's with `-c user.name` and `-c user.email`. Pushing either repository needs the user's approval, the fork's `soft-panels` branch first.

---

### Task 2: Sign-in and lock button sizes

**Files (in the `lib_ui` fork):**
- Modify: `ui/widgets/widgets.style` (the `RoundButton` struct), `ui/widgets/buttons.cpp`

**Files (tdesktop):**
- Modify: `Telegram/SourceFiles/intro/intro.style`, `Telegram/SourceFiles/intro/intro_widget.cpp`, `Telegram/SourceFiles/intro/intro_code.cpp`
- Modify: `Telegram/SourceFiles/window/window_lock_widgets.style`, `Telegram/SourceFiles/window/window_lock_widgets.cpp`

**Interfaces:**
- Consumes: Task 1's corner, which these styles get by setting no radius.
- Produces, in the fork's `RoundButton` style struct: `minWidth: pixels;` — 0 in every existing style. When the style's `width` is 0 or negative and no full width is set, the button is at least this wide, before its padding.
- Produces, in `intro/intro.style`:

```
softPanelsIntroNext: RoundButton(defaultActiveButton) {
	width: -48px;
	minWidth: 160px;
	height: 36px;
	textTop: 8px;
	style: TextStyle(semiboldTextStyle) {
		font: font(boxFontSize semibold);
	}
}
softPanelsIntroFragment: RoundButton(softPanelsIntroNext) {
	icon: introFragmentIcon;
	iconOver: introFragmentIconOver;
	iconPosition: point(-10px, 6px);
}
```

- Produces, in `window/window_lock_widgets.style`: `softPanelsPasscodeSubmit: RoundButton(softPanelsIntroNext) { minWidth: 160px; }`

- [ ] **Step 1: Add `minWidth` to the fork**

Add the field to the struct after `height`. In `RoundButton::resizeToText`, in the branch for `_st.width <= 0`, use the larger of `innerWidth - _st.width` and `_st.minWidth` before the padding is added. The other three branches are unchanged.

- [ ] **Step 2: Add the three styles**

As given under Interfaces. `introNextButton`, `introFragmentButton` and `passcodeSubmit` stay; other code reads `st::introNextButton.width` as the sign-in column's width.

- [ ] **Step 3: Choose the sign-in style in one place and keep it centered**

In `intro_widget.cpp` add `[[nodiscard]] const style::RoundButton &DefaultNextStyle()` to the file's unnamed namespace: `st::softPanelsIntroNext` under `Ui::Material::SoftPanels()`, `st::introNextButton` otherwise. Use it for `_nextStyle` in the `Widget` constructor and for the fallback in `Widget::setupStep`. In `CodeWidget::nextButtonStyle` return `&st::softPanelsIntroFragment` under Soft Panels in place of `&st::introFragmentButton`.

`Widget::updateControlsGeometry` centers the button, but nothing calls it when only the label changes. In `Widget::setupNextButton`, after `setText`, subscribe to `_next->widthValue()` in `_stepLifetime` and call `updateControlsGeometry()`. With the fixed-width upstream style the width never changes, so nothing moves there.

- [ ] **Step 4: Choose and center the lock button**

In the `PasscodeLockWidget` constructor pass `st::softPanelsPasscodeSubmit` under Soft Panels. In `PasscodeLockWidget::resizeEvent` place the button at `_passcode->x() + (_passcode->width() - _submit->width()) / 2`, which is the old position when the widths match. In `PasscodeLockWidget::setDeriving` read `_submit->st().numbersTextFg` in place of `st::passcodeSubmit.numbersTextFg`.

- [ ] **Step 5: Build and check**

Run: `cmd /c .ai\setup\build-target.cmd Telegram`

Start `out\Debug\Lumigram.exe -workdir <scratch folder>\` for a signed-out profile. The start step shows a 36 px button, centered, about 160 px wide, with 10 px corners; the card is 6 px shorter than before. Go on to the QR step, which has no button, and to the phone step: the button is centered under the 300 px column when it appears, and the step transition does not jump. Switch to a language with a longer label, from the start step's language link or from Settings > Language: the button grows and stays centered. Compare the start step with panel A of the reference.

The lock screen needs a signed-in profile with a passcode: the button is centered under the field, and the "Log out" link sits under it as before. If no such profile can be run here, write "not run" in the record and leave it for the user's look.

The code step's Fragment button and the password and sign-up steps need an account and are not run.

With the layout off: both screens match captures taken before this task.

- [ ] **Step 6: Commit in the fork, move the pointer, commit the app**

```bash
git -C Telegram/lib_ui commit -am "Added a minimum width to round button styles."
git add Telegram/lib_ui Telegram/SourceFiles/intro/intro.style Telegram/SourceFiles/intro/intro_widget.cpp Telegram/SourceFiles/intro/intro_code.cpp Telegram/SourceFiles/window/window_lock_widgets.style Telegram/SourceFiles/window/window_lock_widgets.cpp docs/ui-modernization/polish-plan.md
git commit -m "Made the sign-in and lock buttons smaller under Soft Panels. [skip ci]"
```

---

### Task 3: Tinted confirming button

**Files (in the `lib_ui` fork):**
- Modify: `ui/widgets/soft_controls.h`, `ui/widgets/soft_controls.cpp`, `ui/widgets/buttons.h`, `ui/widgets/buttons.cpp`, `ui/widgets/widgets.style`, `ui/layers/box_layer_widget.cpp`

**Files (tdesktop):**
- Modify: `Telegram/SourceFiles/window/window_material_fills.h`, `Telegram/SourceFiles/window/window_material_fills.cpp`, `Telegram/SourceFiles/window/window_soft_panels.cpp`
- Test: `Telegram/SourceFiles/tests/test_window_material.cpp`

**Interfaces:**
- Produces, in `namespace Window::Material` (`window/window_material_fills.h`):
  - `struct ButtonTint { QColor rest; QColor over; QColor label; };`
  - `[[nodiscard]] ButtonTint ComputeButtonTint(const QColor &label, const std::vector<QColor> &grounds, bool dark);` — pure. `rest` and `over` are `label` with the alpha from Global Constraints. `label` is `Ui::EnsureTextContrast` of the input at 4.5 over `Composite(over, ground)` for every ground.
- Produces, in `namespace Ui` (fork, `ui/widgets/soft_controls.h`):
  - `struct SoftButtonTint { QColor rest; QColor over; QColor label; };`
  - `void SetSoftButtonTint(Fn<SoftButtonTint(const QColor &label)> resolver);` — process-wide; empty by default.
  - `[[nodiscard]] std::optional<SoftButtonTint> TintForButton(const QColor &label);` — `std::nullopt` while `SoftControls()` is off or no resolver is set.
- Produces, on `Ui::RoundButton`: `void setSoftTinted(bool tinted);`
- Produces, in the fork's `widgets.style`: `softButtonMinWidth: 72px;`

- [ ] **Step 1: Write the failing test**

```cpp
void TestButtonTint() {
	using namespace Window::Material;
	struct Case {
		const char *name;
		QColor label;
		QColor ground;
		bool dark;
	};
	const auto cases = std::array{
		Case{ "day link", QColor(0x16, 0x8a, 0xcd), QColor(0xff, 0xff, 0xff), false },
		Case{ "night link", QColor(0x6a, 0xb2, 0xf2), QColor(0x23, 0x31, 0x41), true },
		Case{ "day red", QColor(0xd1, 0x4e, 0x4e), QColor(0xff, 0xff, 0xff), false },
		Case{ "night red", QColor(0xec, 0x39, 0x42), QColor(0x23, 0x31, 0x41), true },
		Case{ "green on cream", QColor(0x2e, 0x9d, 0x4a), QColor(0xff, 0xf8, 0xe7), false },
		Case{ "yellow on plum", QColor(0xf2, 0xc9, 0x4c), QColor(0x1f, 0x1a, 0x2e), true },
	};
	for (const auto &c : cases) {
		const auto tint = ComputeButtonTint(c.label, { c.ground }, c.dark);
		Check(Near(tint.rest.alphaF(), c.dark ? 0.20 : 0.14), c.name);
		Check(Near(tint.over.alphaF(), c.dark ? 0.28 : 0.22), c.name);
		Check(tint.rest.rgb() == c.label.rgb(), c.name);
		Check(tint.over.rgb() == c.label.rgb(), c.name);
		Check(
			Ui::CountContrast(tint.label, Composite(tint.over, c.ground))
				>= 4.5,
			c.name);
	}
	const auto white = QColor(0xff, 0xff, 0xff);
	const auto link = QColor(0x16, 0x8a, 0xcd);
	Check(ComputeButtonTint(link, { white }, false).label != link,
		"a weak label is moved");
	const auto black = QColor(0, 0, 0);
	Check(ComputeButtonTint(black, { white }, false).label == black,
		"a readable label is kept");
	const auto grey = QColor(0xc0, 0xc0, 0xc0);
	const auto both = ComputeButtonTint(link, { white, grey }, false);
	Check(
		Ui::CountContrast(both.label, Composite(both.over, white)) >= 4.5
			&& Ui::CountContrast(both.label, Composite(both.over, grey))
				>= 4.5,
		"the label reads on every ground");
}
```

Add it after `TestButtonRadius` and call it from `main()`. The first four cases are the sheet's own inputs.

- [ ] **Step 2: Build and confirm failure**

Run: `cmd /c .ai\setup\build-target.cmd test_window_material`
Expected: the build fails because `ComputeButtonTint` is not declared.

- [ ] **Step 3: Implement `ComputeButtonTint` and run the test**

Run: `cmd /c .ai\setup\build-target.cmd test_window_material` then `.\out\Debug\test_window_material.exe; $LASTEXITCODE`
Expected: `failures: 0` and `0`.

- [ ] **Step 4: Implement the toolkit side**

Recheck `RoundButton::paintEvent` and `BoxLayerWidget::addButton` at the pinned commit first.

- `TintForButton` and `SetSoftButtonTint` as given.
- `RoundButton::setSoftTinted` stores the flag and resizes to the text again. A button is drawn tinted when the flag is set, `TintForButton(_st.textFg->c)` has a value, no brush override is set, and `ControlFill(_st.textBg)` is fully transparent. Then `paintEvent` draws one rounded rectangle with `rest`, or with `over` while hovered or pressed, in place of both fills, and the text takes `label` unless a text color override is set. The ripple and everything else are unchanged.
- While drawn tinted, the button is at least `st::softButtonMinWidth` wide, by the same rule as Task 2's `minWidth`.
- `BoxLayerWidget::addButton`: when the button just added is the only one in `_buttons` and is a `RoundButton`, call `setSoftTinted(true)`. Left and top buttons are never marked.

- [ ] **Step 5: Set the resolver in the app**

In `Window::SoftPanels::RefreshSoftControls`, under Soft Panels, set a resolver that returns `ComputeButtonTint(label, grounds, dark)` as a `Ui::SoftButtonTint`, and an empty one otherwise. `dark` is `Ui::IsDarkPalette(*style::main_palette::get())`. The grounds are `st::windowBg->c`, `st::boxBg->c` and `st::historyReplyBg->c`, the conversation action's solid fill, while `Ui::Material::Active()` is false; otherwise `Composite(Ui::Material::Fill(role), end)` for the roles Popup and Composer and both ends of `AcrylicRange(dark)`. The resolver reads these on every call and keeps no cache.

- [ ] **Step 6: Build and check**

Run: `cmd /c .ai\setup\build-target.cmd Telegram`

Open a confirming box. One that needs no account is Settings > Language with another language picked; if the signed-out settings do not offer it, use a signed-in profile. The box shows a tinted button on the right and a bare label beside it, 6 px apart, both with 10 px corners. Hover and press the tinted one. Open a box with a red confirming button in a signed-in profile (delete a chat): the tint and label are red. A box with one "OK" or "Close": the button is tinted and 72 px wide. A box whose first button is filled: unchanged. A wide box whose button is a label kind, such as removing a sticker set: the tint spans the box; look at it and record how it reads. Switch night mode with a box open: the tint follows. Compare with panels A, B and D.

With the layout off: boxes match captures taken before this task.

- [ ] **Step 7: Commit in the fork, move the pointer, commit the app**

```bash
git -C Telegram/lib_ui commit -am "Added a tinted look for a box's first button."
git add Telegram/lib_ui Telegram/SourceFiles/window/window_material_fills.h Telegram/SourceFiles/window/window_material_fills.cpp Telegram/SourceFiles/window/window_soft_panels.cpp Telegram/SourceFiles/tests/test_window_material.cpp docs/ui-modernization/polish-plan.md
git commit -m "Tinted the confirming button of boxes under Soft Panels. [skip ci]"
```

---

### Task 4: Conversation action capsule

**Files (in the `lib_ui` fork):**
- Modify: `ui/widgets/widgets.style` (the `FlatButton` struct), `ui/widgets/buttons.cpp`

**Files (tdesktop):**
- Modify: `Telegram/SourceFiles/chat_helpers/chat_helpers.style`

**Interfaces:**
- Consumes: `Ui::TintForButton` (Task 3) and `Ui::ButtonRadius` (Task 1).
- Produces, in the fork's `FlatButton` style struct: `capsuleHeight: pixels;` and `capsulePadding: pixels;` — 0 in every existing style.

- [ ] **Step 1: Add the fields and set them**

Add the two fields after `textTop`. In `chat_helpers.style` add `capsuleHeight: 32px;` and `capsulePadding: 20px;` to `softPanelsComposeButton` and to `softPanelsUnblock`. `ComposeButtonStyle()` and `HistoryWidget` already choose these styles under Soft Panels.

- [ ] **Step 2: Paint the capsule**

Recheck `FlatButton::paintEvent` at the pinned commit first. When `_st.capsuleHeight` is above 0, the text is not empty, and `TintForButton` of the color the text would be drawn in has a value: after the ripple and before the text, draw a rounded rectangle centered in the strip, `capsuleHeight` high and the text's width plus twice `capsulePadding` wide, never wider than the button, with `ButtonRadius(0, _st.capsuleHeight)`, filled with `rest`, or `over` while hovered. Draw the text in `label` unless a color override is set. The button's size, text position and click area do not change.

- [ ] **Step 3: Build and check**

Run: `cmd /c .ai\setup\build-target.cmd Telegram`

This needs a signed-in profile. Open a channel that is not joined: "JOIN CHANNEL" sits in a capsule, and a click anywhere in the strip joins. Check the same strip for a joined channel, whose gift and message icons sit at the strip's ends and must stay clear of the capsule, a bot that was not started and a blocked user, whose capsule is red. A frozen account's strip has no capsule. Check day and night, and compare with panels A and B. If no signed-in profile can be run here, write "not run" in the record and leave it for the user's look.

With the layout off: the strip matches a capture taken before this task.

- [ ] **Step 4: Commit in the fork, move the pointer, commit the app**

```bash
git -C Telegram/lib_ui commit -am "Added a capsule to flat buttons."
git add Telegram/lib_ui Telegram/SourceFiles/chat_helpers/chat_helpers.style docs/ui-modernization/polish-plan.md
git commit -m "Drew the conversation action as a capsule under Soft Panels. [skip ci]"
```

---

### Task 5: Checks and record

**Files:**
- Create: `docs/ui-modernization/checks/polish-buttons.md`
- Modify: `docs/ui-modernization/polish-plan.md`, `docs/ui-modernization/architecture.md`, `docs/ui-modernization/polish-references/v8-buttons/README.md`

- [ ] **Step 1: Capture the four places**

Sign-in start step, lock, a confirming box and the conversation action; day and night; 100% and 200%; with material on and with "Use window transparency" off. Put each beside the matching panel of the reference. Record every difference, with those already listed under [Differences from the sheet](#differences-from-the-sheet).

- [ ] **Step 2: Measure contrast**

Run `tools\Measure-Contrast.ps1` on native captures of a tinted box button, a red one and the capsule, at rest and hovered, day and night, as [the checks guide](../checks/README.md) shows. Pass: every label at 4.5:1 or more. Record the label colors the app produced next to the sheet's `#11689a`, `#9ecdf7`, `#a73e3e` and `#f59297`. The filled button's own contrast is recorded, not judged: it is the theme's.

- [ ] **Step 3: Run the check rows**

Solid parity with the layout off, scale at 125% and 150%, and a right-to-left language for the four places, by the [check rows](README.md#check-rows-used-by-element-plans). Tab through a confirming box and through the sign-in step: record what the toolkit draws on a focused button of each kind, and whether the focused button can be told apart. A missing focus mark is recorded as a finding; it is not fixed in this plan.

- [ ] **Step 4: Survey what is left**

List in the record, from the style files: every box style with `buttonWide` and its button's height; every `RoundButton` style 40 px high or more, with the screen it belongs to; the seven styles with a 6 or 8 px radius of their own; the conversation-area buttons that still use `historyComposeButton` directly. This is the list the next button plan starts from.

- [ ] **Step 5: The user's look**

Ask the user to look at the four places in a real, focused window in their everyday theme. Record what they say with the date. The workstream is not done before this.

- [ ] **Step 6: Update the records and commit**

Add the three hooks to the architecture's [toolkit fork hooks](../architecture.md#toolkit-fork-hooks) and the tint to its [element styling](../architecture.md#element-styling-c9c15) section. Update V8's row in the polish plan's [tracking](../polish-plan.md#tracking) table. Add the outcome to the V8 record.

```bash
git add docs/ui-modernization
git commit -m "Recorded the button checks. [skip ci]"
```

## Done when

- `test_window_material.exe` reports `failures: 0` with `TestButtonRadius` and `TestButtonTint` in it.
- With Soft Panels on, the four places match the reference apart from the recorded differences, and every tinted label measures 4.5:1 or more.
- With the layout off, captures of the same places match those taken before Task 1.
- The user has looked at the result in a real window.
- `checks/polish-buttons.md` holds the captures, the measurements, the rows not run and the survey.

## Not in this plan

- Wide single-action buttons in boxes, and the other 40 to 52 px buttons.
- 32 px box buttons, and the 32 px height and 16 px side padding for the other default buttons.
- The filled button's color and its 2.67:1 label contrast in the default day theme.
- The conversation-area buttons that do not use the soft compose styles: the pinned section, the admin log, search in chat and the selection controls.
- A focus ring or a disabled look.
