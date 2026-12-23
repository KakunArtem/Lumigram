# Header Picture Implementation Plan (V6)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels, show the chat's picture left of its name in the conversation header in the normal layout.

**Architecture:** `TopBarWidget` already creates the picture for each chat and hides it in the normal layout. One condition shows it, a new `UserpicButton` style gives it the mockup's size, and one style value sets its distance from the panel edge. No `lib_ui` change.

**Tech Stack:** C++20, Qt 6 Widgets, Telegram `.style` files; the disposable `-testagent` overlay from V1 in `.ai\v1`.

**Spec:** the [V6 record](../polish-references/v6-header-heading/README.md) and the [polish plan](../polish-plan.md), workstream 4.

**Visual reference:** [header picture](../polish-references/v6-header-heading/header-picture.png).

**Depends on:** nothing.

Date: 2026-12-23. Status: done. The user approved the plan and the
built result on 2026-12-23 ([checks](../checks/polish-header-picture.md)). Written against
tdesktop `988cc7bedf` and `lib_ui` `2a3dc83b`.

## Decisions this plan builds on

- **The picture in the header: yes.** The user started V6 on 2026-12-23 after
  it was described to them.
- **No heading above the chat list.** The single row stays.
- **38 px everywhere.** Narrow windows and separate chat windows show the
  picture at 42 px today. The user chose option A on 2026-12-23: 38 px there
  too, under Soft Panels. It replaces the polish plan's "narrow layout
  unchanged".

## What the user will see

| Header | Picture |
| --- | --- |
| Private chat, group, channel, bot | Its picture, 38 px, 12 px from the edge, 10 px before the name |
| Saved Messages | The bookmark picture the chat list shows |
| Scheduled, pinned messages, one person's messages inside Saved Messages | The same picture as in a narrow window today |
| With a back arrow | After the arrow |
| Topic in a group | None, as in a narrow window today |
| Archive, or a group's topic list in the left column | None, as today |
| Community | Its own 34 px picture, unchanged |

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- With "Use Soft Panels layout" off, captures are identical to those taken
  before.
- Clicks do not change: the picture stays transparent to the mouse, so a click
  on it is a click on the bar.
- Sizes live in `info/info.style`.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.
- Commit only when the user has asked for it, and push only with their
  approval. No attribution trailers.

## Review Focus

- **Long names.** The name gets 43 px less room. It must still end before the
  buttons, with its badge. Pinned by Task 1 Step 4.
- **Everything placed from the same left edge.** Name, status, "connecting",
  typing and the area that opens the members list all use `_leftTaken`.
  Pinned by the status hover in Task 1 Step 4.
- **Selecting messages, search in chat and reporting.** The bar slides or
  hides its parts; the picture must move and hide with them. Pinned by Task 1
  Step 4.
- **Community and topic list bars.** They share the class but have their own
  picture rules. Pinned by the condition in Task 1 Step 3.

## Task 1: Show the picture

**Files:**

- Modify: `Telegram/SourceFiles/info/info.style`
- Modify: `Telegram/SourceFiles/history/view/history_view_top_bar_widget.cpp`
- Modify: `docs/ui-modernization/DESIGN.md`

**Interfaces:**

- Consumes: `Ui::Material::SoftPanels()`, `TopBarWidget::communityChatsListBar()`.
- Produces: `st::topBarSoftInfoButton`, `st::topBarSoftInfoLeft`.

- [x] **Step 1: Capture the header before the change.** In a copy of the V1
  overlay, open the real window with a made-up session and add a person with a
  long name, a group and a group with a topic. Capture each header and Saved
  Messages, with the layout on and off, day and night, at 100%, 125%, 150% and
  200%, in the normal and the narrow layout.

- [x] **Step 2: Add the failing checks.** With the layout on, in the normal
  layout, find the `Ui::UserpicButton` in the header and check that it is
  shown, that its circle is 38 px wide and starts 12 px from the panel, and
  that `titleLeft()` is 60 px, each scaled. Run it: every check fails, since
  the picture is hidden.

- [x] **Step 3: Write the change.** After `topBarInfoButton` in `info.style`:

```style
topBarSoftInfoButton: UserpicButton(topBarInfoButton) {
	size: size(50px, topBarHeight);
	photoSize: 38px;
}
topBarSoftInfoLeft: 10px;
```

  The picture starts 2 px inside the button, so 10 px puts it 12 px from the
  edge, and the button ends 10 px after it. In
  `history_view_top_bar_widget.cpp`:

```cpp
const style::UserpicButton &TopBarWidget::infoButtonStyle() const {
	return communityChatsListBar()
		? st::topBarCommunityInfoButton
		: Ui::Material::SoftPanels()
		? st::topBarSoftInfoButton
		: st::topBarInfoButton;
}
```

  In `updateInfoButtonVisibility`:

```cpp
	const auto shown = (communityChatsListBar() && !rootChatsListBar())
		? communityUserpicShown()
		: (Ui::Material::SoftPanels()
			|| _controller->adaptive().isOneColumn()
			|| !_primaryWindow);
```

  In `updateControlsGeometry`, the branch for a hidden back button:

```cpp
	} else if (_back->isHidden()) {
		const auto soft = Ui::Material::SoftPanels()
			&& _info
			&& !_info->isHidden()
			&& !communityChatsListBar();
		_leftTaken = soft
			? st::topBarSoftInfoLeft
			: st::topBarArrowPadding.right();
	} else {
```

  Add `topBarSoftInfoLeft` to the spacing table in `DESIGN.md` and update the
  row count there.

- [x] **Step 4: Build and run.** The checks from Step 2 pass. With the layout
  off, every capture equals Step 1. With it on, only the header differs, and a
  topic's header does not. Also check: the long name ends before the first
  button; the status hover area starts at the status; selecting a message,
  search in chat with and without a back arrow, and reporting leave no
  picture behind; a click on the picture opens the same panel as a click on
  the name.

**Added by the review:** the Recent Actions page
(`history/admin_log/history_admin_log_section.cpp`) uses `topBarSoftInfoButton`
too, and `refreshInfoButton` gives the picture a click handler, so that a
screen reader's press opens the profile. Both have a check.

## Task 2: Record and the user's look

**Files:**

- Create: `docs/ui-modernization/checks/polish-header-picture.md`
- Modify: `polish-plan.md`, `README.md`, `polish-references/README.md` and the
  V6 record

- [x] **Step 1: Independent review** of the change by a fresh reader.
- [x] **Step 2: Build without the overlay** and run the `DESIGN.md` check.
- [x] **Step 3: Write the record** with before and after captures.
- [x] **Step 4: The user's look.** Send the reference and the built captures
  together. Ask them to open a private chat, a group, Saved Messages and a
  topic, search in a chat, select a message, and make the window narrow.

Done when the checks pass, the user approves the look and the record is
written.
