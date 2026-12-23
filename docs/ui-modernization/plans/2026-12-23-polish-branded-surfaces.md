# Branded Surfaces Implementation Plan (V4)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels, the sign-in start screen, the empty conversation area and the About box show Lumigram's own mark.

**Architecture:** A small helper, `Ui::Brand`, holds the icon's gradient and paints the glow. The start step keeps its place in the sign-in code, its texts and its button; the mark goes above them in the card where the blue cover was. The empty area paints one icon above its label. The About box gets a centered head in place of its title. No `lib_ui` change.

**Tech Stack:** C++20, Qt 6 Widgets, Telegram `.style` files; the disposable `-testagent` overlay from V8 in `.ai\v8`, which already opens the start step.

**Spec:** the [V4 record](../polish-references/v4-branded-surfaces/README.md) and the [polish plan](../polish-plan.md), workstream 6.

**Visual reference:** [start screen](../polish-references/v4-branded-surfaces/choice-start.png), [no chat open](../polish-references/v4-branded-surfaces/choice-empty.png), [About box](../polish-references/v4-branded-surfaces/choice-about.png).

**Depends on:** V8, which has landed.

Date: 2026-12-23. Status: built with 1A, 2B and 3A, the user's choice that day,
and approved by them. [Record](../checks/polish-branded-surfaces.md).
Written against tdesktop `49527eede8` and `lib_ui` `7b55b355`.

## Choices this plan needs

The user started V4 on 2026-12-23. The tasks below are written for the
suggested answers; the last column says what another answer changes.

| # | Choice | Suggested | Another answer |
| --- | --- | --- | --- |
| 1 | Start screen: A full, B quiet | A. It is seen once per sign-in | B drops the window glow and the button's gradient: Task 1 Steps 5 and 6 |
| 2 | No chat open: A in color, B faint | B. It is seen at every start, and the user found bright details in the main window too noticeable twice (the light top edge, the selected chat) | A paints the letter with the gradient and a glow: Task 2 Step 3 |
| 3 | About box: A the Lumigram icon, B the icon picked in Settings | A. One mark everywhere, and its glow fits it | B uses `Window::LogoNoMargin()` without the glow: Task 3 Step 3 |

Assumed, from the polish plan: all of it shows only with "Use Soft Panels
layout" on. Off, and on other platforms, the plane and today's About box stay.

## Changed while building

- The mark slides up ahead of the texts as it fades. Fading in place, the
  title's fade passed over it as a pale box.
- The letter's opacity is 0.22, not 0.28: the label's color by day is close to
  black.
- `Ui::Brand` has `PaintMark`, the glow and the icon together, and takes
  whether the theme is dark for the window's glow.
- The version pill is reached like the link before it: buttons take Tab focus
  only for screen readers. The box had no name for them before either; the
  name is a label, as it was.
- Added at the user's request: smaller Forward, Send now, Delete and Cancel
  buttons while messages are selected.

## What the user will see

| Place | Change | Stays |
| --- | --- | --- |
| Start screen | The mark, 96 px, in the card above the name; the card in the middle of the window; soft color at the window's sides; a gradient button with dark text | The texts, the button's size and what it does, the language link |
| No chat open | The letter, 72 px high, above the label | The label and its text |
| About box | The mark, 72 px, the name and the version centered; the version as a pill | The three texts with their links, what the version opens, Close |

The steps after the start screen keep their look. The paper plane inside the
QR code stays: it tells people to scan it with Telegram's own app.

## Differences from the first sheet

- The button is 36 px high and as wide as its label with a minimum of 160 px,
  as V8 built it, not 300 by 42.
- The glow keeps clear of the window's top. The title bar is a separate widget,
  and a color behind it would end in a hard line there.
- The letter is the icon's own shape, not a redrawn one.
- The description's gray becomes `windowSubTextFg`, which is kept readable
  while transparency is on. `introDescriptionFg` is not, and is 2.85:1 by day.

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- With "Use Soft Panels layout" off, captures are identical to those taken
  before.
- The brand colors appear only on these three surfaces. They are constants, not
  palette keys, so themes do not change them.
- Gradient stops, from `icon.svg`: 0 `#3EE6D6`, 0.3 `#86D2EE`, 0.58 `#A9BDF2`,
  0.82 `#AE96F2`, 1 `#A96AF0`. Label on it: `#0F1C26`.
- Nothing moves on its own, and no new animation is added.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.
- Commit only when the user has asked for it, and push only with their
  approval. No attribution trailers.

## Review Focus

- **Small window.** At 380 by 480 the card, with the language link under the
  button, must fit. Pinned by Task 1 Step 7.
- **Going to the QR step and back.** The cover slides away today. The mark must
  fade with the texts, the glow must not blink, and the button must not turn
  blue on its way out. Pinned by Task 1 Step 7.
- **A theme change on the start screen.** The cover is cached per palette; the
  mark and glow are not. Pinned by Task 1 Step 7.
- **A low conversation area.** Where the letter has no room, only the label
  shows, where it is today. Pinned by Task 2 Step 4.
- **A long version text.** Canary builds add a commit to it. The pill must stay
  inside the box. Pinned by Task 3 Step 4.

## Task 1: The start screen

**Files:**

- Create: `Telegram/SourceFiles/ui/ui_brand.h`, `Telegram/SourceFiles/ui/ui_brand.cpp`
- Modify: `Telegram/cmake/td_ui.cmake`, `Telegram/cmake/test_window_material.cmake`
- Modify: `Telegram/SourceFiles/intro/intro.style`, `intro_step.h`, `intro_step.cpp`, `intro_widget.h`, `intro_widget.cpp`
- Test: `Telegram/SourceFiles/tests/test_window_material.cpp`

**Interfaces:**

- Consumes: `Ui::Material::SoftPanels()`, `Window::AppIcons()`,
  `RoundButton::setBrushOverride`, `RoundButton::setTextFgOverride`.
- Produces, in namespace `Ui::Brand`:

```cpp
[[nodiscard]] QGradientStops GradientStops(bool over = false);
[[nodiscard]] QColor LabelColor();
[[nodiscard]] QBrush ButtonBrush(bool over);

void PaintGlow(QPainter &p, const QRect &mark);
void PaintWindowGlow(QPainter &p, const QRect &window, float64 opacity);
```

- [x] **Step 1: Capture today's screens.** In a copy of the V8 overlay in
  `.ai\v4`, capture the start step, the QR step, the window with no chat open
  and the About box: layout on and off, transparency on and off, day and
  night, at 100%, 125%, 150% and 200%.

- [x] **Step 2: Write the failing unit test.** `TestBrandButtonReads()`: the
  contrast of `LabelColor()` is at least 4.5 on every stop of
  `GradientStops(false)` and of `GradientStops(true)`. By hand: 4.95 on
  `#A96AF0`, the darkest stop, and 5.83 on its hovered color. It does not
  compile before Step 3.

- [x] **Step 3: Write `Ui::Brand`.** Hovered stops are the stops mixed with 12%
  white. `ButtonBrush` is a horizontal `QLinearGradient` in
  `QGradient::ObjectMode`, so that it follows the button's width. `PaintGlow`
  paints two radial gradients, cyan up left and violet down right, each fading
  to nothing at 24% of the mark's size outside it; peak alpha 0.62.
  `PaintWindowGlow` paints one at the left edge in the middle and one at the
  right edge below it, peak alpha 0.34 and 0.30 by day and 0.24 and 0.26 at
  night, both ending below the top of `window`.

- [x] **Step 4: Put the mark in the card.** In `intro.style`:

```style
introBrandMark: 96px;
introBrandDescription: FlatLabel(introCoverDescription) {
	textFg: windowSubTextFg;
}
```

  `Step` gets `[[nodiscard]] bool brandCover() const`, which is `_hasCover &&
  Ui::Material::SoftPanels()`. With it:

  - `contentTop()` puts the card in the middle of the window: half of the
    height left after `introNextTop`, the button's height and the card's bottom
    padding. The texts and the button keep their offsets from it.
  - the mark starts at the card's top padding, `introSoftPanelsCard`, below
    `contentTop()`, and `Widget::cardRect()` starts the card from the mark;
  - `paintCover` under Soft Panels paints the glow and
    `AppIcons().front().logoNoMargin` in place of the band, with the opacity it
    gets from its `top`: 1 at 0, 0 at `-introCoverHeight`. The QR step paints
    it too while the start step leaves, so the check there is
    `SoftPanels()`, not `brandCover()`;
  - `prepareCoverMask` does nothing;
  - `Widget` uses 0 instead of `introCoverHeight` for the top controls.

- [x] **Step 5: Paint the window glow** in `Widget::paintEvent`, after the
  window surface and before the card, with the opacity of the step change from
  `_coverShownAnimation`.

- [x] **Step 6: Give the button its gradient.** In `Widget::setupNextButton`: on
  the start step set `ButtonBrush` and `LabelColor()` and switch the brush on
  `QEvent::Enter` and `QEvent::Leave`; on a step that shows the button with
  another label clear both. A step without a button, as the QR step, leaves
  them, so that the button does not change color while it slides away.

- [x] **Step 7: Build and run.** With the layout on, check: the card is centered
  to 1 px; the mark is 96 px, scaled, and lies inside the card; the gradient's
  end colors are at the button's ends, and other colors are there while it is
  hovered; at 380 by 480 the card with a language link is inside the window;
  halfway to the QR step and back the mark is half visible and the button is
  still the gradient; the phone step's button is the theme's; after a theme
  change the card and glow are the new theme's. With it off, every capture
  equals Step 1.

## Task 2: No chat open

**Files:**

- Create: `Telegram/Resources/icons/brand_letter.svg`
- Modify: `Telegram/SourceFiles/chat_helpers/chat_helpers.style`
- Modify: `Telegram/SourceFiles/history/history_widget.cpp`
- Modify: `docs/ui-modernization/DESIGN.md`

- [x] **Step 1: Make the icon.** `brand_letter.svg` is the letter's path from
  `Telegram/Resources/art/icon.svg`, filled with one color, in a 65 by 72 box;
  the style names it `brand_letter-65x72`.

- [x] **Step 2: Add the failing check.** With no chat open and the layout on,
  the area above the label contains the letter's shape. It fails: the area is
  empty.

- [x] **Step 3: Paint it.** `softPanelsEmptyLetter` is the icon and
  `softPanelsEmptyLetterSkip` is 18 px. In the branch of
  `HistoryWidget::paintEvent` that paints `lng_willbe_history`, under Soft
  Panels, move the label down by half of the letter's height and skip, and
  paint the letter above it in `msgServiceFg` at opacity 0.28. That color is
  chosen for the ground under the label, wallpaper included. If the two do not
  fit in the area, do neither.

- [x] **Step 4: Build and run.** The check from Step 2 passes. The letter and
  the label together are centered; with an area lower than both, only the label
  shows, where it is today; opening a chat leaves nothing of either. Also with
  a wallpaper, transparency off. With the layout off, captures equal those from
  Task 1.

## Task 3: The About box

**Files:**

- Modify: `Telegram/SourceFiles/boxes/boxes.style`, `Telegram/SourceFiles/boxes/about_box.cpp`

- [x] **Step 1: Add the failing check.** With the layout on, the box has a
  72 px mark, the name and a `Ui::RoundButton` with the version, all centered.
  It fails: the name is the box's title, and the version is a link.

- [x] **Step 2: Keep one click handler.** Move the version's click code into a
  function that both the link and the pill use, unchanged.

- [x] **Step 3: Build the head.** Under Soft Panels, instead of `setTitle` and
  the link: the mark with `Ui::Brand::PaintGlow` in a widget of its own, hidden
  from screen readers; the name in `aboutBrandTitle`, 20 px semibold,
  centered; the version in `aboutBrandVersion`, a `RoundButton` from
  `defaultBoxButton`, 24 px high, with `setFullRadius(true)` and
  `setSoftTinted(true)`. That gives it V8's readable tint, which only a style
  with a transparent `textBg` gets; in a theme without one it is a plain label. In `boxes.style`, `aboutBrandMark` is 72 px. The three texts and Close
  stay.

- [x] **Step 4: Build and run.** The check passes; the version opens the
  changelog and is reached with Tab; a version text with a commit stays inside
  the box; the box fits in a 380 by 480 window and scrolls if it must; the box
  is named "Lumigram" for screen readers as today. With the layout off, the
  captures equal those from Task 1.

## Task 4: Record and the user's look

**Files:**

- Create: `docs/ui-modernization/checks/polish-branded-surfaces.md`
- Modify: `DESIGN.md`, `polish-plan.md`, `README.md`,
  `polish-references/README.md` and the V4 record

- [x] **Step 1: Independent review** of the change by a fresh reader.
- [x] **Step 2: Build without the overlay,** run `test_window_material` and the
  `DESIGN.md` check.
- [x] **Step 3: Write the record** with before and after captures.
- [x] **Step 4: The user's look.** Send the reference and the built captures
  together. The start screen needs a signed-out app: for a look without signing
  out, start the Debug app with an empty folder as its `-workdir`.

Done when the checks pass, the user approves the look and the record is
written.

## Not in this plan

- The plane in the QR code and in the proxy box's QR code.
- The texts and links of the About box. Its GitHub link opens Telegram's
  source, not this fork's.
- The lock screen and the steps after the start screen.
