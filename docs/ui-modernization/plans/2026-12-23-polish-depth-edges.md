# Depth and Edges Implementation Plan (V1)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels, put a soft two-layer shadow under the message field, the floating date and the jump buttons, and a thin light line along the top edge of panels and bars.

**Architecture:** One painter in `ui/ui_material_bars.cpp` draws both shadow layers with the toolkit's `Ui::BoxShadow`, which leaves the shape itself empty. The composer's shadow is a mouse-transparent widget laid over the message list and the composer, so one widget paints all four sides. The highlight is a 1 px strip painted over the existing outlines. No `lib_ui` change.

**Tech Stack:** C++20, Qt 6 Widgets, Telegram `.style` files; `test_window_material` for the color rule; a disposable `-testagent` overlay in `.ai\v1`, copied from `.ai\v2`; PowerShell.

**Spec:** the [V1 depth and edges record](../polish-references/v1-depth-edges/README.md) and its [sheet](../polish-references/v1-depth-edges/depth-edges.html); the [polish plan](../polish-plan.md), workstream 3.

**Visual reference:** [shadow](../polish-references/v1-depth-edges/choice-shadow.png), right column; [highlight](../polish-references/v1-depth-edges/choice-highlight.png), right column.

**Depends on:** [V2 shape scale](2026-12-23-polish-shape-scale.md), done: shadows are cached per corner radius.

Date: 2026-12-23. Status: built and approved by the user the same day; see
the [checks](../checks/polish-depth-edges.md). Written against
tdesktop `a8334effca` and `lib_ui` `2a3dc83b`.

## Decisions this plan builds on

Confirmed by the user on 2026-12-23, from the two pictures above:

- **Two layers** for the shadow of the message field, the date and the jump
  button, heavier at night.
- **The top highlight, yes.**

Changed after the user's first look, the same day, from
[this picture](../polish-references/v1-depth-edges/fixes-first-look.png):

- **No highlight by day.** It was too noticeable. The steps below still show
  the first version. The night one was removed later the same day, also at
  the user's request.
- **Two full containers.** The chat list gets its left side: a 6 px margin and
  four 14 px corners, with the folder column inside when it is shown.

## Differences from the sheet

Found while reading the code for this plan. The first three change what the
user will see, so they are named when the plan is presented.

- **Menus and popups keep today's shadow.** With menu transparency on, which
  is the default, `PopupMenu::validateCompositingSupport` leaves no room for
  a shadow and `updateRoundingOverlay` paints none: Windows draws it. The
  other popups paint `defaultBoxShadow`, a 5 px blur, in padding made for it.
  The sheet's 32 px blur needs wider padding, which moves every popup. A
  notification card fills its whole window, so it has no room at all. E3
  is therefore the highlight only.
- **Menus get no highlight.** Windows draws the edge of a transparent menu,
  and the toolkit draws no outline on the others.
- **By day the highlight is on panels and bars only, and only with window
  transparency on.** On a white surface it would erase the top border and
  show nothing in its place.
- **The search field gets no highlight.** It is an input set into the panel,
  and no level in the sheet lists it.
- **The date gets no border.** It has none today; the sheet drew one. While
  it floats it gets the shadow and, at night, the highlight. A date resting
  between messages stays as it is.
- **Four more buttons match the jump button.** Mentions, reactions, poll
  votes and the stash button stand in the same column. The chat list's
  scroll-to-top button and the admin log's jump button keep their shadow
  image and get the night highlight.
- **Shadows are black.** `Ui::BoxShadow` paints black; the sheet's day shadow
  was a very dark blue. At 6% and 10% the difference is not visible.

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- Shadow, at 100%: contact layer blur 2 px, offset 0, 1; wide layer blur
  16 px, offset 0, 6. Opacity by day 0.06 and 0.10; at night 0.30 and 0.32.
- Highlight: 1 px (`softPanelsBorderWidth`), white at 0.80 by day and 0.20 at
  night. "Night" is `Ui::IsDarkPalette(*style::main_palette::get())`.
- Nothing changes size or moves, and no click lands anywhere new.
- With "Use Soft Panels layout" off, captures match those taken before.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.
- Commit only when the user has asked for it, and push only with their
  approval. No attribution trailers.

## Review Focus

- **Scrolling under the composer's shadow.** The strip above the field lies
  over the message list. It must not smear or leave a trail. Pinned by Task 1
  Step 2, before any product screen uses it.
- **The field changing height or being replaced.** A multi-line draft, a
  reply bar, the bot keyboard, chat search, a join button: the shadow follows
  the shape or goes away, and never stays behind. Pinned by Task 1 Step 2 for
  the widget and by Task 4 Step 5 in real chats.
- **Opening another chat.** During the slide the field stays still while the
  messages move. The shadow must stay with the field. Pinned by Task 1 Step 5
  and Task 4 Step 5.
- **The date fading out.** Its shadow is taller than the area the list
  repaints today, so an unchanged repaint area leaves a dark line. Pinned by
  Task 2 Step 4.
- **Switching day and night while the app is open.** Shadows and highlight
  change at once. Pinned by the capture order in every scenario: night first,
  then day, in one run.

---

## File structure

| Path | Task | Responsibility |
| --- | --- | --- |
| `Telegram/SourceFiles/window/window_soft_panels.style` | 1 | The four shadow styles |
| `Telegram/SourceFiles/ui/ui_material_bars.{h,cpp}` | 1, 3 | `PaintFloatingShadow`, `FloatingShadow`, `PaintTopHighlight` |
| `Telegram/SourceFiles/history/history_widget.{h,cpp}` | 1 | The shadow under the main composer |
| `Telegram/SourceFiles/history/view/controls/history_view_compose_controls.{h,cpp}` | 1, 3 | The same for topics, replies, scheduled and welcome messages |
| `Telegram/SourceFiles/history/view/history_view_service_message.{h,cpp}`, `history_view_element.{h,cpp}` | 2 | The floating date |
| `Telegram/SourceFiles/history/history_inner_widget.cpp`, `history/view/history_view_list_widget.cpp`, `history/admin_log/history_admin_log_inner.cpp` | 2 | Which date floats, and what is repainted |
| `Telegram/SourceFiles/chat_helpers/chat_helpers.style`, `history/view/history_view_corner_buttons.{h,cpp}` | 2 | The button column |
| `Telegram/SourceFiles/ui/ui_material.{h,cpp}`, `tests/test_window_material.cpp` | 3 | The highlight's color rule and its test |
| `Telegram/SourceFiles/window/window_soft_panels.cpp`, `window/notifications_manager_default.cpp`, `ui/controls/jump_down_button.cpp` | 3 | Highlight paint calls |
| `.ai/v1/` (ignored by Git) | 1, 2, 3 | The disposable scenario, its runner and captures |
| `docs/ui-modernization/` | 4 | Token list, record, tracking |

---

### Task 1: The shadow and the composer

**Files:**
- Modify: `Telegram/SourceFiles/window/window_soft_panels.style`, `Telegram/SourceFiles/ui/ui_material_bars.h`, `Telegram/SourceFiles/ui/ui_material_bars.cpp`, `Telegram/SourceFiles/history/history_widget.h`, `Telegram/SourceFiles/history/history_widget.cpp`, `Telegram/SourceFiles/history/view/controls/history_view_compose_controls.h`, `Telegram/SourceFiles/history/view/controls/history_view_compose_controls.cpp`
- Create, never committed: `.ai/v1/scenario-v1.cpp`, `.ai/v1/run.ps1`, `.ai/v1/compare.ps1`, `.ai/v1/build-full.cmd`

**Interfaces:**
- Produces, in `Ui::Material`:

```cpp
[[nodiscard]] QMargins FloatingShadowExtend(); // empty with the layout off
void PaintFloatingShadow(QPainter &p, const QRect &body, int radius);

class FloatingShadow final : public RpWidget {
public:
	FloatingShadow(not_null<QWidget*> parent, int radius);
	void setBody(QRect body); // in the parent's coordinates; empty hides
};
```

- [ ] **Step 1: Add the styles and the painter**

In `window_soft_panels.style`:

```style
softPanelsShadowContact: BoxShadow {
	blurRadius: 2px;
	offset: point(0px, 1px);
	opacity: 0.06;
}
softPanelsShadowContactNight: BoxShadow(softPanelsShadowContact) {
	opacity: 0.30;
}
softPanelsShadowWide: BoxShadow {
	blurRadius: 16px;
	offset: point(0px, 6px);
	opacity: 0.10;
}
softPanelsShadowWideNight: BoxShadow(softPanelsShadowWide) {
	opacity: 0.32;
}
```

`PaintFloatingShadow` paints wide, then contact. `Ui::BoxShadow` caches one radius per object and the app uses three, so keep a pair per radius in a `base::flat_map` in the `.cpp`, and pass the day or night opacity to `BoxShadow::paint`. It returns at once with the layout off or an empty body.

`FloatingShadow` is transparent for mouse events. `setBody` sets its geometry to the body plus `FloatingShadowExtend()` and shows or hides it. It repaints on `RepaintOnFillsChanged` and `style::PaletteChanged()`. It paints nothing while `Active() && Grabbing()`, because then the slide animation paints the field's shape itself.

- [ ] **Step 2: Test scrolling before using it anywhere**

Read `Telegram/SourceFiles/test/README.md` first. Copy `run.ps1`, `compare.ps1` and `build-full.cmd` from `.ai\v2\` to `.ai\v1\`; in `run.ps1` and `compare.ps1` replace `v2` with `v1` and `V2_` with `V1_`. Use new fixture folders: a reused throwaway profile painted night with the day palette during V2.

In `scenario-v1.cpp` keep the setup parts of `.ai\v2\scenario-v2.cpp`. Build a `composer` stage in a shown window: a 480 × 420 host painted with `st::windowBg`, a `Ui::ElasticScroll` in its upper 346 px holding 2000 px of 20 px stripes with text, a 448 × 60 body at 16, 346 painted with `PaintRoundedSurface` and `st::softPanelsComposeRadius`, and a `FloatingShadow` for it above both. "On screen" is `QScreen::grabWindow` of the window cut to the host; "fresh" is `host->grab()`. Run it with material off, since an Acrylic window cannot be compared this way.

| Check | Pass |
| --- | --- |
| Control: no `FloatingShadow`, 40 scroll steps of 7 px | on screen equals fresh |
| With it, 40 steps of 7 px down, then up | on screen equals fresh after every tenth step |
| Body grows by 40 px and the list shrinks by 40, then back | on screen equals fresh; equal to the first capture at the end |
| `setBody({})` | equal to the control |
| A click 4 px above the body | reaches the list |

Run, after `python3 .agents\skills\process-inbox\scripts\workspace.py build-wait`:
`powershell -NoProfile -ExecutionPolicy Bypass -File .ai\v1\run.ps1 -Name scroll -Scales 100,150`
Expected: every line reads `ok=True`, no `bad runs`.

If the control passes and a shadow check fails, stop and tell the user. The fallback is a shadow on the sides and below only, painted by the composer's own parent; it shows a faint step beside the field's top edge, so the choice is theirs.

- [ ] **Step 3: Capture today's look**

Add the `composer` captures, night first and day last: `composer-<day|night>`, and the same with a two-line body, `composer-tall-<day|night>`. Run with `-Name before -Scales 100,125,150,200` and the `FloatingShadow` left out.

- [ ] **Step 4: Put it under the main composer**

`HistoryWidget` gets `std::unique_ptr<Ui::Material::FloatingShadow> _composerShadow`, created only with Soft Panels on, with `st::softPanelsComposeRadius`, and:

```cpp
void updateComposerShadow(); // setBody(_showAnimation ? QRect() : fieldBackgroundRect())
```

- The top of the field is the bottom of the list, so any change of its height
  passes through the list's layout. Call it at the end of
  `updateControlsGeometry`; in `updateHistoryGeometry` right after the block
  that resizes `_scroll`, before the later early returns; and in the
  `gsl::finally` guard of `updateControlsVisibility`, which has several exits.
- `orderWidgets()` raises it first, so everything raised there stays above it.
- `paintAnimationBackground` calls `PaintFloatingShadow` for the rectangle it already picks, before `paintComposerBackground`.

`fieldBackgroundRect()` already covers replies, forwards, the bot keyboard, the join and unblock buttons, and is empty in chat search.

- [ ] **Step 5: Put it under the other composers**

`ComposeControls` gets the same member, created when `_regularWindow` is set and Soft Panels is on, as a child of its section with `_st.radius`. Its body is the geometry of the visible one of `_wrap` and `_writeRestricted`, or empty when both are hidden; update it from their `geometryValue()` and `shownValue()`. `raisePanels()` raises it first. `ComposeControls::paintAnimationBackground` calls `PaintFloatingShadow` before `paintBackground`. Stories pass no `_regularWindow`, so they do not change.

- [ ] **Step 6: Capture and compare**

Run with `-Name task1 -Scales 100,125,150,200`, then `compare.ps1 -A before -B task1 -Scale <scale>` for each.
Expected: layout off, `different=0`. Layout on, only pixels outside the body and inside its extend differ. By eye against the right column of `choice-shadow.png`: soft by day, clearly visible at night, no hard line beside the field's top edge.

- [ ] **Step 7: Commit**

```powershell
git add Telegram/SourceFiles/window/window_soft_panels.style Telegram/SourceFiles/ui/ui_material_bars.h Telegram/SourceFiles/ui/ui_material_bars.cpp Telegram/SourceFiles/history/history_widget.h Telegram/SourceFiles/history/history_widget.cpp Telegram/SourceFiles/history/view/controls/history_view_compose_controls.h Telegram/SourceFiles/history/view/controls/history_view_compose_controls.cpp
git commit -m "Added a soft shadow under the message field. [skip ci]"
```

---

### Task 2: The floating date and the jump buttons

**Files:**
- Modify: `Telegram/SourceFiles/history/view/history_view_service_message.h`, `Telegram/SourceFiles/history/view/history_view_service_message.cpp`, `Telegram/SourceFiles/history/view/history_view_element.h`, `Telegram/SourceFiles/history/view/history_view_element.cpp`, `Telegram/SourceFiles/history/history_inner_widget.cpp`, `Telegram/SourceFiles/history/view/history_view_list_widget.cpp`, `Telegram/SourceFiles/history/admin_log/history_admin_log_inner.cpp`, `Telegram/SourceFiles/chat_helpers/chat_helpers.style`, `Telegram/SourceFiles/history/view/history_view_corner_buttons.h`, `Telegram/SourceFiles/history/view/history_view_corner_buttons.cpp`

**Interfaces:**
- Consumes: `PaintFloatingShadow`, `FloatingShadowExtend` from Task 1.
- Produces: a trailing `bool floating = false` on `DateBadge::paint` and on the three `ServiceMessagePainter::PaintDate` overloads that take a `ChatStyle`, passed down to `PaintPreparedDate`; the styles `historyToDownSoft`, `historyUnreadMentionsSoft`, `historyUnreadReactionsSoft`, `historyUnreadPollVotesSoft` and `historyStashSoft`.

- [ ] **Step 1: Capture today's look**

Add to the scenario and run with `-Name before2 -Scales 100,125,150,200`:

- `date-<day|night>`: a date from `PaintDate` over two painted bubbles.
- `corner-<day|night>`: real `CornerButtons` on an `ElasticScroll` with a delegate that shows the down button with a count of 3, mentions and stash.

- [ ] **Step 2: The date**

`PaintPreparedDate` computes its bubble rectangle once and, when `floating`, calls `PaintFloatingShadow` for it with `Ui::HistoryServiceMsgRadius()` before the bubble. The painter's opacity already carries the fade.

The three lists pass `!dateInPlace`. In the same functions, the early exit for a date above the clip adds `FloatingShadowExtend().bottom()` to `dateHeight`, and each `repaintScrollDateCallback` adds it to `updateHeight`. Both add 0 with the layout off.

- [ ] **Step 3: The buttons**

Each new style derives from its present one and changes `iconBelow` and `iconBelowOver` to the circle without the `history_down_shadow` layer. `CornerButtons` picks the set once, in its constructor, by `Ui::Material::SoftPanels()`.

A button has 5 px around its circle and `_column` is masked to the buttons, so neither can paint a 16 px shadow. Add a mouse-transparent `base::unique_qptr<Ui::RpWidget> _shadows`, created with the layout on, stacked under `_column` and with its geometry. It paints `PaintFloatingShadow` for the circle (`rippleAreaPosition`, `rippleAreaSize`) of each button that is not hidden. `updatePositions` updates its geometry and repaints it.

- [ ] **Step 4: Test the date's fade**

Scenario stage `date-fade`: a widget that paints stripes and a floating date with the same clip and early-exit rule as the lists, repainting only the area `repaintScrollDateCallback` now computes, with the opacity going 1, 0.5, 0.
Expected: at 0 the on-screen image equals the stripes alone. With the old `updateHeight` the same check fails; run it once that way to see it fail.

- [ ] **Step 5: Capture and compare**

Run with `-Name task2`, compare `before2` with `task2` at all four scales.
Expected: layout off, `different=0`. Layout on: one shadow per button, none cut at the button's edge, the count badge in front of it, and the arrow and circle unchanged.

- [ ] **Step 6: Commit**

```powershell
git add Telegram/SourceFiles/history Telegram/SourceFiles/chat_helpers/chat_helpers.style
git commit -m "Added the soft shadow to the floating date and jump buttons. [skip ci]"
```

---

### Task 3: The top highlight

**Files:**
- Modify: `Telegram/SourceFiles/ui/ui_material.h`, `Telegram/SourceFiles/ui/ui_material.cpp`, `Telegram/SourceFiles/ui/ui_material_bars.h`, `Telegram/SourceFiles/ui/ui_material_bars.cpp`, `Telegram/SourceFiles/window/window_soft_panels.h`, `Telegram/SourceFiles/window/window_soft_panels.cpp`, `Telegram/SourceFiles/window/notifications_manager_default.cpp`, `Telegram/SourceFiles/ui/controls/jump_down_button.cpp`, `Telegram/SourceFiles/history/view/history_view_corner_buttons.cpp`, `Telegram/SourceFiles/history/view/history_view_service_message.cpp`
- Test: `Telegram/SourceFiles/tests/test_window_material.cpp`

**Interfaces:**
- Produces, in `Ui::Material`:

```cpp
[[nodiscard]] QColor TopHighlight(Surface surface, bool dark); // invalid: none
void PaintTopHighlight(QPainter &p, const QPainterPath &shape, Surface surface);
```

- [ ] **Step 1: Write the failing test**

Add to `test_window_material.cpp` and call it from `main()` after `TestMaterialFillMirror()`:

```cpp
void TestTopHighlight() {
	using Ui::Material::TopHighlight;
	const auto all = { Surface::Window, Surface::Navigation,
		Surface::Conversation, Surface::Bar, Surface::Composer,
		Surface::Popup };
	for (const auto active : { false, true }) {
		Ui::Material::SetActive(active);
		for (const auto surface : all) {
			const auto night = TopHighlight(surface, true);
			Check(night.rgb() == QColor(255, 255, 255).rgb()
				&& night.alpha() == 51, "night highlight is white at 0.20");
			const auto day = TopHighlight(surface, false);
			const auto shown = active
				&& (surface == Surface::Window || surface == Surface::Bar);
			Check(day.isValid() == shown,
				"day highlight only on translucent panels and bars");
			Check(!shown || day.alpha() == 204, "day highlight is at 0.80");
		}
	}
	Ui::Material::SetActive(false);
}
```

- [ ] **Step 2: Run it and see it fail**

Run: `cmd /c .ai\setup\build-target.cmd test_window_material`
Expected: a compile error, `TopHighlight` is not a member of `Ui::Material`.

- [ ] **Step 3: Implement both functions**

`TopHighlight` goes in `ui_material.cpp`. `PaintTopHighlight` goes in `ui_material_bars.cpp`: with the layout on and a valid color, it fills, antialiased, the part of `shape` that `shape` moved down by `st::softPanelsBorderWidth` does not cover. That gives the sheet's line, which thins out along the corners.

Run: `cmd /c .ai\setup\build-target.cmd test_window_material` then `.\out\Debug\test_window_material.exe; $LASTEXITCODE`
Expected: `0`.

- [ ] **Step 4: Capture today's look, then paint it**

Capture with `-Name before3`: `bar-<day|night>` from `.ai\v2\scenario-v2.cpp`; `panel-<day|night>`, a 400 × 160 `Window::SoftPanels::PanelFrame` with all corners round; `notify-<day|night>`, `FinishCard` on a filled image; `search-<day|night>`, also from V2.

Then call `PaintTopHighlight` after the existing outline in:

| Where | Surface |
| --- | --- |
| `PanelFrame::paintEvent`, with the panel's shape kept from `resizeEvent` | `Window` |
| `PaintPillOutline`: every bar, both ways they are built | `Bar` |
| `PaintSurfaceOutline`, unless its surface is `Bar`, which there is only the search field: composer, autocomplete, emoji panel, folder icon panel | the caller's |
| `FinishCard` | `Popup` |
| `JumpDownButton::paintEvent` and `StashButton::paintEvent`, on the circle, after `iconBelow` and before the ripple | `Popup` |
| `PaintPreparedDate` when `floating`, after the bubble | `Popup` |

- [ ] **Step 5: Capture and compare**

Run with `-Name task3` at all four scales and compare with `before3`; run the Task 1 and 2 captures again too.
Expected: layout off, `different=0`. `search-*`: `different=0`. Day with material off: `different=0`. Everything else differs only in the top edge down to the end of the corners. By eye against the right column of `choice-highlight.png`, with the corner zoomed to 6x: one even line, no gap or notch where it meets the side border.

- [ ] **Step 6: Commit**

```powershell
git add Telegram/SourceFiles/ui Telegram/SourceFiles/window Telegram/SourceFiles/history/view Telegram/SourceFiles/tests/test_window_material.cpp
git commit -m "Added a light top edge to panels and bars. [skip ci]"
```

---

### Task 4: Levels, record and the user's look

**Files:**
- Create: `docs/ui-modernization/checks/polish-depth-edges.md`, `docs/ui-modernization/checks/images/polish-depth-edges/`
- Modify: `docs/ui-modernization/DESIGN.md`, `docs/ui-modernization/README.md`, `docs/ui-modernization/architecture.md`, `docs/ui-modernization/polish-plan.md`, `docs/ui-modernization/polish-references/README.md`, `docs/ui-modernization/polish-references/v1-depth-edges/README.md`

- [ ] **Step 1: Fill "Elevation" in `DESIGN.md`**

| Level | Surfaces | Edge | Shadow |
| --- | --- | --- | --- |
| E0 Panel | Navigation, conversation and third-column panels | Border, highlight | None |
| E1 Resting | Bars inside a panel | Border, highlight | None |
| E2 Floating | Message field, floating date, jump buttons | Border where there is one; highlight at night | `softPanelsShadowContact` and `softPanelsShadowWide`, with their `Night` pairs |
| E3 Popup | Emoji panel, autocomplete, folder icon panel, notification card; menus | Border; highlight at night, not on menus | As upstream, or from Windows |
| E4 Layer | Boxes over the dimmed window | Unchanged | Unchanged |

Add the highlight's two values and the rule for when it shows. The shadow styles are blocks, not single values, so the list's check does not read them and still reports 38 rows.

- [ ] **Step 2: Measure contrast**

At night the shadow darkens the list above the field and the area around the date. Run `docs\ui-modernization\tools\Measure-Contrast.ps1` on `composer-night` and `date-night` for message text inside the shadow. Expected: 4.5:1 or more.

- [ ] **Step 3: Build clean and review**

Build without the scenario and confirm `git status --short Telegram/SourceFiles/test` prints nothing. Have the three commits' diff reviewed by someone who did not write it (superpowers:requesting-code-review), and fix what holds up.

- [ ] **Step 4: Write the record and update the documents**

`checks/polish-depth-edges.md` takes the form of [the V2 record](../checks/polish-shape-scale.md), with every [check row](README.md#check-rows-used-by-element-plans). Save one day and one night picture of the built result under `checks/images/polish-depth-edges/`. Update V1's rows in `polish-plan.md` and the reference index, and link the record from `README.md`.

- [ ] **Step 5: The user's look**

The capture scenario has no account, so real chats are seen here for the first time. Send the user, with the request, `choice-shadow.png`, `choice-highlight.png` and the two pictures of the built result. Ask them to look in `out\Debug\Lumigram.exe`, focused, in their everyday theme and then the other one:

- scroll a long chat fast, and watch the strip just above the message field;
- write a message of several lines, reply to a message, and open chat search;
- switch between chats, and watch the field during the slide;
- a channel with a Join button, and a bot with its keyboard open;
- scroll up until the date and the jump button appear, then let the date fade;
- the top edge of the panels and of a pinned message.

Record what they say with the date. The workstream is not done before this.

- [ ] **Step 6: Commit**

```powershell
git add docs/ui-modernization
git commit -m "Recorded the depth and edges checks. [skip ci]"
```

## Done when

- The field, the floating date and the jump buttons have the two-layer shadow, day and night.
- Panels and bars have the light top edge; by day only with transparency on.
- The scroll test passes and no shadow stays behind.
- With the layout off, captures at all four scales match those from before.
- The user has looked at it in a real window.

## Not in this plan

- New shadows for menus, dropdowns, the emoji panel and notifications.
- The sign-in and lock cards; [V4](../polish-references/v4-branded-surfaces/README.md) redesigns those screens.
- Message bubbles, which keep today's look.
- Separate shadows for a suggested post's bar or a bot keyboard in topics and replies: one shadow goes around them and the field.
