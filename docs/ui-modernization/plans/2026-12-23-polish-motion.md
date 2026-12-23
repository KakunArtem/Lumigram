# Motion Implementation Plan (V3)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels, the selected highlight glides to the next chat and the next folder, and sliding bars open fast and settle.

**Architecture:** A small helper, `Ui::SelectionGlide`, holds where the highlight started and one animation. The chat list paints the moving highlight in slices, one per row, because each row paints its own background; the folder column paints it once, under its buttons. Bars change with one line in `lib_ui`'s `SlideWrap`.

**Tech Stack:** C++20, Qt 6 Widgets, `Ui::Animations::Basic`, `anim::easeOutCubic`; the disposable `-testagent` overlay from the light tint in `.ai\tint`.

**Spec:** the [V3 record](../polish-references/v3-motion/README.md) and the [polish plan](../polish-plan.md), workstream 5.

**Visual reference:** [try it](../polish-references/v3-motion/motion-live.html), and [a still picture](../polish-references/v3-motion/motion-live.png) one third into each movement.

**Depends on:** nothing. V8's `lib_ui` hooks have landed.

Date: 2026-12-23. Status: approved by the user on 2026-12-23 and built;
they approved the result the same day ([checks](../checks/polish-motion.md)).
Written against tdesktop `b6f8dc6ca5` and `lib_ui` `2a3dc83b`.

## Decisions this plan builds on

- The user started V3 on 2026-12-23.
- The highlight is the [light tint](../checks/chat-list.md#light-tint-2026-12-23)
  they chose the same day.
- **The glide at 180 ms, and the bars.** The user chose both on 2026-12-23
  after trying the moving reference. The bars keep their 150 ms, since other
  animations are timed to match them.
- **Menus stay instant**, see [Not in this plan](#not-in-this-plan).

## Differences from the sheet

- **The curve is `anim::easeOutCubic`, not a new one.** It is at 70% after one
  third of the time and 96% after two thirds; the sheet's curve is at 73% and
  95%. It differs visibly only in the first 15 ms. The chat list already uses
  it, also over 150 ms, for the archive and for removed rows. So there is no
  new curve and no curve test.
- **The reply strip does not slide today.** It appears at once, and stays so.
  The sheet says otherwise.
- **The timing set stays in the sheet.** Only the glide's 180 ms is new, so it
  is the only new constant.

## What the user will see

| Action | Motion |
| --- | --- |
| Click another chat, or move with the keyboard, both rows in view | The highlight glides there in 180 ms. The chat opens at once |
| Click again during a glide | It turns to the new chat from where it is |
| The old or the new row is out of view | It switches at once, as today |
| Search results, a community's lists, dragging a pinned chat | It switches at once, as today |
| Another folder in the folder column | The highlight and the blue marker glide |
| Pinned message, group call, requests and other sliding bars; sections that unfold in settings | The same 150 ms, fast at first, then settling |
| "Interface animations" off | Nothing moves, as today |

Folder tabs above the chat list already have their own moving underline and do
not change.

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- With "Use Soft Panels layout" off, captures are identical and bars open
  evenly, as before.
- The chat opens as fast as before. Nothing waits for the glide.
- `lib_ui` is committed and pushed before the app, each only with the user's
  approval. No attribution trailers.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.

## Review Focus

- **Opening a chat blocks the app for a moment,** in the click and again in its
  first paint. A clock would skip most of the glide. One late frame moves it on
  by at most 20 ms. Pinned by Task 2 Step 4.
- **The list changes during a glide.** A new message can move the row. The
  target is looked up on every frame, so the highlight ends on the right row.
  Pinned by Task 2 Step 4.
- **Rows kept as images while scrolling.** With transparency off, the list
  paints cached pictures of rows. A row under the highlight must not come from
  that cache. Pinned by Task 2 Step 3.
- **A see-through highlight.** Two slices that overlap would show as a darker
  line between rows. Each slice is clipped to its row. Pinned by Task 2 Step 4.
- **Arrows beside unfolding sections** turn evenly while the section now
  settles. Look at the accounts list in the main menu, the permissions box and
  a profile's opening hours. Pinned by Task 1 Step 3.

## Task 1: Bars that settle

**Files:**

- Modify: `Telegram/lib_ui/ui/wrap/slide_wrap.cpp`
- Modify: `docs/ui-modernization/architecture.md`

**Interfaces:**

- Consumes: `Ui::SoftControls()`, `anim::easeOutCubic`.

- [x] **Step 1: Add the failing check.** In a copy of the `.ai\tint` overlay,
  call `anim::SetSlowMultiplier(10)`, make a `Ui::SlideWrap<>` with a 100 px
  child, call `toggle(true, anim::type::normal)` and read its height 500 ms
  later. Expect 65 to 80 px with the layout on and 28 to 42 px with it off.
  Run it: the first one fails.

- [x] **Step 2: Write the change.** Include `ui/widgets/soft_controls.h`, and
  in `SlideWrap<RpWidget>::toggle`:

```cpp
				_duration,
				SoftControls() ? anim::easeOutCubic : anim::linear);
```

  Add a row to the architecture's toolkit fork hooks: "`SlideWrap` opens and
  closes on `anim::easeOutCubic` | read from `SoftControls()` | V3".

- [x] **Step 3: Build and run.** Both checks pass. Also check that closing ends
  at 0 px and hidden, that a toggle in the middle turns back without a jump,
  and that with `anim::SetDisabled(true)` the height is final at once.
  The three places with arrows were read in the code, not captured.

## Task 2: The glide in the chat list

**Files:**

- Create: `Telegram/SourceFiles/ui/ui_selection_glide.h`, `.cpp`
- Modify: `Telegram/cmake/td_ui.cmake`, `Telegram/cmake/test_window_material.cmake`
- Modify: `Telegram/SourceFiles/dialogs/dialogs_inner_widget.h`, `.cpp`
- Modify: `Telegram/SourceFiles/dialogs/ui/dialogs_layout.h`, `.cpp`
- Test: `Telegram/SourceFiles/tests/test_window_material.cpp`

**Interfaces:**

- Produces: `Ui::SelectionGlideRect(from, to, progress)` and
  `Ui::SelectionGlide` with `start(from)`, `stop()`, `rect(to)`, `area(to)`;
  `PaintContext::selectionGlide`.

- [x] **Step 1: Write the failing unit test** and call it from `main`:

```cpp
void TestSelectionGlideRect() {
	const auto from = QRect(0, 62, 300, 62);
	const auto to = QRect(0, 310, 300, 80);
	Check(Ui::SelectionGlideRect(from, to, 0.) == from, "glide starts at from");
	Check(Ui::SelectionGlideRect(from, to, 1.) == to, "glide ends at to");
	Check(
		Ui::SelectionGlideRect(from, to, 0.5) == QRect(0, 186, 300, 71),
		"glide moves and resizes halfway");
	Check(
		Ui::SelectionGlideRect(to, from, 0.5) == QRect(0, 186, 300, 71),
		"glide works upwards");
}
```

- [x] **Step 2: Write the helper.** Both files get the usual license header.
  Add them to `td_ui.cmake` and `test_window_material.cmake`, then build and
  run `test_window_material`.

```cpp
#pragma once

#include "ui/effects/animations.h"

#include <QtCore/QRect>

namespace Ui {

[[nodiscard]] QRect SelectionGlideRect(
	const QRect &from,
	const QRect &to,
	float64 progress);

class SelectionGlide final {
public:
	explicit SelectionGlide(Fn<void()> repaint);

	void start(const QRect &from);
	void stop();

	[[nodiscard]] bool animating() const;
	[[nodiscard]] std::optional<QRect> rect(const QRect &to) const;
	[[nodiscard]] QRect area(const QRect &to) const;

private:
	bool step(crl::time now);

	const Fn<void()> _repaint;
	Animations::Basic _animation;
	QRect _from;
	crl::time _last = 0;
	crl::time _elapsed = 0;

};

} // namespace Ui
```

```cpp
#include "ui/ui_selection_glide.h"

namespace Ui {
namespace {

constexpr auto kGlideDuration = crl::time(180);
constexpr auto kMaxStep = crl::time(20); // Opening a slow chat must not eat the glide.

} // namespace

QRect SelectionGlideRect(
		const QRect &from,
		const QRect &to,
		float64 progress) {
	return QRect(
		anim::interpolate(from.x(), to.x(), progress),
		anim::interpolate(from.y(), to.y(), progress),
		anim::interpolate(from.width(), to.width(), progress),
		anim::interpolate(from.height(), to.height(), progress));
}

SelectionGlide::SelectionGlide(Fn<void()> repaint)
: _repaint(std::move(repaint))
, _animation([=](crl::time now) { return step(now); }) {
}

void SelectionGlide::start(const QRect &from) {
	stop();
	if (anim::Disabled()) {
		return;
	}
	_from = from;
	_last = crl::now();
	_elapsed = 0;
	_animation.start();
}

void SelectionGlide::stop() {
	_animation.stop();
}

bool SelectionGlide::step(crl::time now) {
	_elapsed += std::clamp(now - _last, crl::time(), kMaxStep);
	_last = now;
	_repaint();
	return (_elapsed < kGlideDuration * anim::SlowMultiplier());
}

bool SelectionGlide::animating() const {
	return _animation.animating();
}

std::optional<QRect> SelectionGlide::rect(const QRect &to) const {
	if (!animating()) {
		return std::nullopt;
	}
	const auto duration = kGlideDuration * anim::SlowMultiplier();
	const auto ratio = std::min(_elapsed / float64(duration), 1.);
	return SelectionGlideRect(_from, to, anim::easeOutCubic(1., ratio));
}

QRect SelectionGlide::area(const QRect &to) const {
	return _from.united(to);
}

} // namespace Ui
```

- [x] **Step 3: Paint it in the list.** In `PaintContext`, after `rightButton`:

```cpp
	const QRect *selectionGlide = nullptr;
```

  `PaintRowBackground` in `dialogs_layout.cpp`, after the `currentBg` fill:

```cpp
	const auto paint = [&](const QRect &row, const QColor &fill) {
		const auto radius = st::dialogsSoftPanelsRowRadius;
		p.save();
		p.setClipRect(geometry, Qt::IntersectClip);
		p.setRenderHint(QPainter::Antialiasing);
		p.setPen(Qt::NoPen);
		p.setBrush(fill);
		p.drawRoundedRect(RowPillRect(row, context.narrow), radius, radius);
		p.restore();
	};
	if (context.selected && !context.softActive) {
		paint(geometry, ::Ui::Material::Active()
			? ::Ui::ControlFill(st::windowBgOver)
			: st::dialogsBgOver->c);
	}
	if (context.selectionGlide) {
		paint(*context.selectionGlide, ::Ui::Material::SelectedFill());
	} else if (context.softActive) {
		paint(geometry, ::Ui::Material::SelectedFill());
	}
```

  In `InnerWidget`, add the member `Ui::SelectionGlide _selectionGlide`, made
  with `[=] { repaintSelectionGlide(); }`, and:

```cpp
Row *InnerWidget::shownActiveRow(const RowDescriptor &entry) const {
	const auto find = [&](Key key) -> Row* {
		const auto row = key ? _shownList->getRow(key) : nullptr;
		return (row && isRowActive(row, entry)) ? row : nullptr;
	};
	if (const auto row = find(entry.key)) {
		return row;
	} else if (const auto topic = entry.key.topic()) {
		return find(Key(topic->owningHistory()));
	} else if (const auto sublist = entry.key.sublist()) {
		return find(Key(sublist->owningHistory()));
	}
	return nullptr;
}

QRect InnerWidget::shownRowRect(not_null<Row*> row) const {
	return QRect(0, row->top(), width(), row->height());
}

std::optional<QRect> InnerWidget::selectionGlideRect() const {
	if (_state != WidgetState::Default || !_pinnedRows.empty()) {
		return std::nullopt;
	}
	const auto row = shownActiveRow(_controller->activeChatEntryCurrent());
	return row ? _selectionGlide.rect(shownRowRect(row)) : std::nullopt;
}

void InnerWidget::startSelectionGlide(
		const RowDescriptor &previous,
		const RowDescriptor &next) {
	const auto was = shownActiveRow(previous);
	const auto now = shownActiveRow(next);
	if (was && was == now) {
		return;
	}
	const auto visible = [&](const QRect &rect) {
		const auto top = dialogsOffset() + rect.y();
		return (top < _visibleBottom) && (top + rect.height() > _visibleTop);
	};
	if (was
		&& now
		&& Ui::Material::SoftPanels()
		&& _state == WidgetState::Default
		&& _pinnedRows.empty()) {
		const auto wasRect = shownRowRect(was);
		const auto from = _selectionGlide.rect(wasRect).value_or(wasRect);
		if (visible(from) && visible(shownRowRect(now))) {
			_selectionGlide.start(from);
			return;
		}
	}
	if (_selectionGlide.animating()) {
		_selectionGlide.stop();
		update();
	}
}

void InnerWidget::repaintSelectionGlide() {
	const auto row = shownActiveRow(_controller->activeChatEntryCurrent());
	if (row) {
		update(_selectionGlide.area(
			shownRowRect(row)).translated(0, dialogsOffset()));
	}
}
```

  Call `startSelectionGlide(previous, next)` in the `activeChatEntryValue`
  handler, before `update(previous)`. Call `_selectionGlide.stop()` in
  `refreshShownList` when the list changes. In `paintEvent`, before `paintRow`:

```cpp
	const auto glide = selectionGlideRect();
	auto rowGlide = QRect();
```

  In `paintRow`, before `cacheAllowed`:

```cpp
		const auto gliding = mayBeActive && glide;
		if (gliding) {
			rowGlide = glide->translated(0, -row->top());
		}
		context.selectionGlide = gliding ? &rowGlide : nullptr;
```

  and add `&& !gliding` to `cacheAllowed`.

- [x] **Step 4: Build and run** at 100% to 200%, day and night, layout on and
  off, transparency on and off. With `anim::SetSlowMultiplier(10)`:
  - one third into a move of one row and of eight rows, 65 to 80% of the way,
    and the captured highlight has one even color across row borders;
  - a second choice in the middle starts where the highlight is;
  - a message that moves the target row, a scroll, a folder change and
    removing the target row each end with exactly one highlighted row;
  - a target or a start out of view, search results and
    `anim::SetDisabled(true)` switch in one frame;
  - after a 600 ms block in the click handler, and after one right behind it,
    the glide has moved no further than without it;
  - a glide cancelled halfway repaints the rows it covered;
  - painting the whole list costs about the same in a glide as at rest.

**Changed by the review:** the first version started its clock after the click,
which still lost the glide to a slow first paint, and a cancelled glide left a
slice of the highlight behind. Both have a check that failed before the fix.

## Task 3: The glide in the folder column

**Files:**

- Modify: `Telegram/SourceFiles/window/window_filters_menu.h`, `.cpp`

**Interfaces:**

- Consumes: `Ui::SelectionGlide` from Task 2.

- [x] **Step 1: Add the failing check.** In the overlay with three folders,
  choose the third and capture one third into the move. Expect the highlight
  and the marker 65 to 80% of the way.

- [x] **Step 2: Write the change.** Move the active part of `PaintFiltersPill`
  into `PaintFiltersSelection(QPainter &p, const QRect &rect)`, unchanged. The
  button keeps its focus ring and hover:

```cpp
void SetupFiltersPill(
		not_null<Ui::SideBarButton*> button,
		Fn<bool()> gliding = nullptr) {
	const auto raw = button.get();
	button->setBackgroundPainter([=](
			QPainter &p,
			const QRect &rect,
			bool active,
			bool over) {
		if (active && (!gliding || !gliding())) {
			PaintFiltersSelection(p, rect);
		}
		PaintFiltersPill(p, rect, over && !active, raw->hasFocus());
	});
}
```

  `SetupFiltersButton` gets the same optional argument and passes it on;
  `prepareButton` gives it `[=] { return glideRect().has_value(); }`. In
  `FiltersMenu`, the member `Ui::SelectionGlide _glide` repaints with
  `_container->update(_glide.area(*activeRect()))` when `activeRect()` is set:

```cpp
std::optional<QRect> FiltersMenu::activeRect() const {
	const auto i = _filters.find(_activeFilterId);
	return (i != end(_filters))
		? Ui::MapFrom(_container, i->second.get(), i->second->rect())
		: std::optional<QRect>();
}

std::optional<QRect> FiltersMenu::glideRect() const {
	const auto active = activeRect();
	return active ? _glide.rect(*active) : std::nullopt;
}
```

  In `setup`, paint under the buttons:

```cpp
	_container->paintRequest() | rpl::on_next([=] {
		if (const auto rect = glideRect()) {
			auto p = QPainter(_container);
			PaintFiltersSelection(p, *rect);
		}
	}, _container->lifetime());
```

  In the `activeChatsFilter` handler, take
  `const auto from = glideRect() ? glideRect() : activeRect();` before
  `_activeFilterId = id`, and after the new button is active:

```cpp
		if (Ui::Material::SoftPanels() && from && activeRect()) {
			_glide.start(*from);
		} else if (_glide.animating()) {
			_glide.stop();
			_container->update();
		}
```

  Stop it in `refresh()` too, since that replaces the buttons.

- [x] **Step 3: Build and run.** The check passes. Also check a second choice
  in the middle, the text-only and icons-only columns, a column that scrolls,
  dragging a folder, renaming one during a glide, and animations off.

## Task 4: Record and the user's look

**Files:**

- Create: `docs/ui-modernization/checks/polish-motion.md`
- Modify: `polish-plan.md`, `README.md`, `plans/README.md`,
  `polish-references/README.md`, the V3 record and `architecture.md`

- [x] **Step 1: Compare with the layout off.** Captures equal those taken
  before the change, apart from the wallpaper noted in the light tint's record.
- [x] **Step 2: Independent review** of the change by a fresh reader.
- [x] **Step 3: Build without the overlay** and run `test_window_material`.
- [x] **Step 4: Write the record** with frames from the app.
- [x] **Step 5: The user's look.** Send the moving reference and the app's
  frames together. Ask them to click chats near and far, click quickly twice,
  switch folders, open a chat with a pinned message, and unfold a section in
  settings.

Done when the checks pass, the user approves how it feels and the record is
written.

## Not in this plan

The menu fade. Transparent menus appear at once because Windows' backdrop
cannot fade, and it is not known whether items can fade over it without
flicker. If the user wants it, a prototype answers that first, with its own
go or no-go.
