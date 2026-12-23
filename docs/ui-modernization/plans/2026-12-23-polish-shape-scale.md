# Shape Scale Implementation Plan (V2)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels, move the last odd corner radius, 9 px, to 10 px, and write the fork's shape and spacing values down in one document.

**Architecture:** Four literals change in three `.style` files that only Soft Panels reads. No C++ and no `lib_ui` change. A new `DESIGN.md` lists each value with its style name and file, and a one-line check compares the document with the style files.

**Tech Stack:** Telegram `.style` files; the disposable `-testagent` overlay from V8 in `.ai\v8`; PowerShell.

**Spec:** the [V2 shape scale record](../polish-references/v2-shape-scale/README.md) and its [sheet](../polish-references/v2-shape-scale/shape-scale.html), panel B "minimal" column and panel D; the [polish plan](../polish-plan.md), workstream 2.

**Visual reference:** [V2 screenshot](../polish-references/v2-shape-scale/shape-scale.png), panel C, middle column.

**Depends on:** [V8 buttons](2026-12-22-polish-buttons.md), built, which put buttons at 10 px.

Date: 2026-12-23. Status: approved by the user on 2026-12-23 and built; see the
[check record](../checks/polish-shape-scale.md). Written against tdesktop
`1871029781` and `lib_ui` `2a3dc83b`.

## Decisions this plan builds on

Confirmed by the user on 2026-12-23:

- **Minimal:** 9 becomes 10. Boxes stay at 8 and menus at 12.
- **The token list is kept** as `DESIGN.md` in `docs/ui-modernization/`.

## Differences from the sheet

Found while reading the code for this plan.

- **Four literals, not three.** `dialogsFilterSoftPanels` sets `borderRadius: 9px`
  beside `dialogsSoftPanelsSearchRadius`. Its fill and border are
  transparent, so it draws nothing today. It moves too, so the field and its
  pill never disagree.
- **Buttons are 10 px, not 4.** The sheet predates V8. `DESIGN.md` lists
  `softPanelsButtonRadius`.
- **Four values the sheet missed.** `softPanelsAutocompleteRowRadius` (8),
  `shareSoftSearchRadius` (18), the share comment's `borderRadius` (18) and
  the theme editor's Save pill (20). All fit the scale or are full pills, so
  none changes; `DESIGN.md` lists them.
- **Not every 9 is ours.** Toasts, tooltips, polls, the media viewer and
  Premium also use 9 px. Upstream draws them the same with Soft Panels off,
  so they stay.
- **The nested-corner rule is not general.** It holds for
  menus and autocomplete lists (12 − 4 = 8). Chat rows in the navigation
  panel (10 in 12, 2 px from its rounded side) do not follow it, and `DESIGN.md` says so
  rather than claim it everywhere.

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- The only product change is `9px` to `10px` in the four values Task 1 names.
- With "Use Soft Panels layout" off, captures are identical to those taken
  before.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.
- Commit only when the user has asked for it, and push only with their
  approval. No attribution trailers.

## Review Focus

- **The focused search field.** Its 1 px accent stroke is painted by separate
  code from the resting border. Both read the same value and must follow the
  same corner. Pinned by Task 1 Step 1's `search-focused` capture.
- **Bars built two ways.** Pinned, call, request and translate bars paint
  through `PaintBar`; the contact status bar and its kind are covered by a
  frame from `AddBarFrame`. Both use
  `PillShape`, so one value moves both. Only the first can be captured without
  an account; the second is in the user's look, Task 2 Step 5.
- **Fractional scales.** 10 px at 125% is not a whole number, and a corner
  that rounds differently from its outline shows a light notch. Pinned by
  Task 1 Step 4.
- **Soft Panels off.** Pinned by Task 1 Step 4's parity comparison.
- **The document drifting from the code.** Pinned by Task 2 Step 2's check,
  which any later change to a value can run again.

---

## File structure

| Path | Task | Responsibility |
| --- | --- | --- |
| `Telegram/SourceFiles/window/window_soft_panels.style` | 1 | `softPanelsBarRadius` |
| `Telegram/SourceFiles/dialogs/dialogs.style` | 1 | `dialogsSoftPanelsSearchRadius`, `dialogsFilterSoftPanels.borderRadius` |
| `Telegram/SourceFiles/window/window.style` | 1 | `themeEditorSoftSampleRadius` |
| `.ai/v2/` (ignored by Git) | 1 | The disposable scenario, its runner and captures |
| `docs/ui-modernization/DESIGN.md` | 2 | The token list |
| `docs/ui-modernization/checks/polish-shape-scale.md` | 2 | The check record |

---

### Task 1: Move 9 px to 10 px

**Files:**
- Modify: `Telegram/SourceFiles/window/window_soft_panels.style`, `Telegram/SourceFiles/dialogs/dialogs.style`, `Telegram/SourceFiles/window/window.style`
- Create, never committed: `.ai/v2/scenario-v2.cpp`, `.ai/v2/run.ps1`, `.ai/v2/compare.ps1`

**Interfaces:**
- Produces: `softPanelsBarRadius`, `dialogsSoftPanelsSearchRadius` and `themeEditorSoftSampleRadius` at `10px`, names unchanged. Task 2 lists them.

- [ ] **Step 1: Write the capture scenario**

Read `Telegram/SourceFiles/test/README.md` first. Copy `.ai\v8\run.ps1` and `.ai\v8\compare.ps1` to `.ai\v2\`, replace `v8` with `v2` and `V8_` with `V2_` in both, and point `$fixtures` at a new empty folder in the session's scratchpad. The old one belongs to a finished session.

In `scenario-v2.cpp` keep these parts of `.ai\v8\scenario-v8.cpp` as they are: `Env`, `Primary`, `Root`, `SetNight`, `Back`, `Grab`, `AddWaited`, the `prepare` branch and the `show` stage with its two premise checks. Drop everything about buttons. Then capture, night first and day last:

| Capture | What is on screen |
| --- | --- |
| `search-<day\|night>`, `search-focused-<day\|night>` | A 240 × 56 `Ui::RpWidget` holding a 34 px high `Ui::InputField` with `st::dialogsFilterSoftPanels`, the pill under it from `Dialogs::Ui::PaintSearchPill(p, field->geometry(), focused)`. With the layout off: the same field with `st::dialogsFilter` and no pill. |
| `bar-<day\|night>` | A real `Ui::RequestsBar`, 420 px wide, with content `{ .count = 3, .isGroup = true }`, after `show()` and `finishAnimating()`. |
| `editor-day` | Last stage: `Window::Theme::StartEditor(Primary(), Data::CloudTheme())`, then the window's right column. It works signed out. |

Sizes go through `style::ConvertScale`. For the search and bar captures also save `<name>-rest`: the same image with a 12 px square at each corner of the pill filled with one flat color. The `-rest` images are what must not change.

- [ ] **Step 2: Capture today's look**

Run, after `python3 .agents\skills\process-inbox\scripts\workspace.py build-wait`:
`powershell -NoProfile -ExecutionPolicy Bypass -File .ai\v2\run.ps1 -Name before -Scales 100,125,150,200`
Expected: every line reads `ok=True`, no `bad runs`, and `git status --short Telegram/SourceFiles/test` prints nothing. Open `before-on-solid-100` and confirm that each piece looks like the "today" column of the sheet's panel C.

- [ ] **Step 3: Change the values**

| File | Value | From | To |
| --- | --- | --- | --- |
| `window/window_soft_panels.style` | `softPanelsBarRadius` | `9px` | `10px` |
| `dialogs/dialogs.style` | `dialogsSoftPanelsSearchRadius` | `9px` | `10px` |
| `dialogs/dialogs.style` | `borderRadius` inside `dialogsFilterSoftPanels` | `9px` | `10px` |
| `window/window.style` | `themeEditorSoftSampleRadius` | `9px` | `10px` |

Run: `git diff --stat -- Telegram`
Expected: three files, 4 insertions, 4 deletions.

- [ ] **Step 4: Capture again and compare**

Run the Step 2 commands with `-Name after`, then for each of 100, 125, 150 and 200:
`powershell -NoProfile -ExecutionPolicy Bypass -File .ai\v2\compare.ps1 -A before -B after -Scale <scale>`

Expected:

- `off-material` and `off-solid`: `different=0`.
- `on-material` and `on-solid`: every `-rest` capture is the same; `search-*`, `search-focused-*`, `bar-*` and `editor-day` differ.
- `editor-day` differs only inside the sample column: at 100%, from 113 to 23 px short of the editor's right edge, give or take the 1 px outline.

If `editor-day` changes between two runs of the same build, compare it by eye and say so in the record.

Look at the `after-on-*` captures at every scale: the outline follows the fill, the focus stroke follows the outline, and no corner has a notch.

- [ ] **Step 5: Commit**

```powershell
git add Telegram/SourceFiles/window/window_soft_panels.style Telegram/SourceFiles/dialogs/dialogs.style Telegram/SourceFiles/window/window.style
git commit -m "Rounded the search field and bars to 10 px under Soft Panels. [skip ci]"
```

---

### Task 2: Token list, record and the user's look

**Files:**
- Create: `docs/ui-modernization/DESIGN.md`, `docs/ui-modernization/checks/polish-shape-scale.md`
- Modify: `docs/ui-modernization/README.md`, `docs/ui-modernization/architecture.md`, `docs/ui-modernization/polish-plan.md`, `docs/ui-modernization/polish-references/README.md`, `docs/ui-modernization/polish-references/v2-shape-scale/README.md`

**Interfaces:**
- Consumes: Task 1's values.
- Produces: `DESIGN.md` with the headings `Radius`, `Border`, `Panel frame`, `Insets`, `Rows`, `Elevation`. V1 fills `Elevation`.

- [ ] **Step 1: Write `DESIGN.md`**

Open with: what it is (the values Soft Panels uses, at 100% scale), that the style files are the source and this list follows them, and the rule for later work: pick a step from the scale; a new number needs a reason written here. Then the sections. Every value row has the form ``| `value` | `styleName` | `file under Telegram/` | where it is used |``, with the value exactly as the style file spells it.

**Radius.** The steps are 8, 10, 12, 14 and 18, and a full pill.

| Value | Style name | File |
| --- | --- | --- |
| `8px` | `boxRadius` | `lib_ui/ui/layers/layers.style` |
| `8px` | `menuSoftItemRadius` | `lib_ui/ui/widgets/widgets.style` |
| `8px` | `mainMenuSoftPanelsRowRadius` | `SourceFiles/window/window.style` |
| `8px` | `peerListSoftPillRadius` | `SourceFiles/boxes/boxes.style` |
| `8px` | `softPanelsAutocompleteRowRadius` | `SourceFiles/chat_helpers/chat_helpers.style` |
| `10px` | `softPanelsBarRadius` | `SourceFiles/window/window_soft_panels.style` |
| `10px` | `softPanelsButtonRadius` | `SourceFiles/window/window_soft_panels.style` |
| `10px` | `dialogsSoftPanelsSearchRadius` | `SourceFiles/dialogs/dialogs.style` |
| `10px` | `dialogsSoftPanelsRowRadius` | `SourceFiles/dialogs/dialogs.style` |
| `10px` | `windowFiltersSoftPanelsRadius` | `SourceFiles/window/window.style` |
| `10px` | `themeEditorSoftSampleRadius` | `SourceFiles/window/window.style` |
| `12px` | `softPanelsNavigationRadius` | `SourceFiles/window/window_soft_panels.style` |
| `12px` | `softPanelsPopupRadius` | `SourceFiles/chat_helpers/chat_helpers.style` |
| `12px` | `popupMenuSoftRadius` | `lib_ui/ui/widgets/widgets.style` |
| `12px` | `themeEditorSoftRowRadius` | `SourceFiles/window/window.style` |
| `14px` | `softPanelsRadius` | `SourceFiles/window/window_soft_panels.style` |
| `14px` | `bubbleRadiusSoftPanels` | `SourceFiles/ui/chat/chat.style` |
| `14px` | `mainMenuSoftPanelsRadius` | `SourceFiles/window/window_main_menu.style` |
| `18px` | `softPanelsComposeRadius` | `SourceFiles/chat_helpers/chat_helpers.style` |
| `18px` | `themeEditorSoftSearchRadius` | `SourceFiles/window/window.style` |
| `18px` | `shareSoftSearchRadius` | `SourceFiles/boxes/share_box.style` |

Below the table, as prose: `softPanelsButtonRadius` is never more than half a button's height and gives way to a style's own radius; `shareSoftComment` has 18 as its `borderRadius`; `themeEditorSoftSave` is a full pill, 20 at 40 px high; the rail's marker (2) and the monitor drawn in notification settings (6) are drawings, not steps. Nested corners: when a shape sits 4 px inside another, its radius is the outer radius less 4, as in menus and autocomplete lists (12 and 8); at wider insets use the step.

**Border, Panel frame, Insets and Rows.**

| Section | Value | Style name | File |
| --- | --- | --- | --- |
| Border | `1px` | `softPanelsBorderWidth` | `SourceFiles/window/window_soft_panels.style` |
| Panel frame | `4px` | `softPanelsGap` | `SourceFiles/window/window_soft_panels.style` |
| Panel frame | `margins(0px, 0px, 6px, 6px)` | `softPanelsFrame` | `SourceFiles/window/window_soft_panels.style` |
| Panel frame | `56px` | `softPanelsTopBarHeight` | `SourceFiles/window/window_soft_panels.style` |
| Panel frame | `64px` | `windowFiltersSoftPanelsWidth` | `SourceFiles/window/window.style` |
| Insets | `margins(12px, 0px, 12px, 4px)` | `softPanelsBarMargins` | `SourceFiles/window/window_soft_panels.style` |
| Insets | `margins(16px, 0px, 16px, 14px)` | `softPanelsComposeMargins` | `SourceFiles/chat_helpers/chat_helpers.style` |
| Insets | `12px` | `settingsCardInset` | `SourceFiles/info/info.style` |
| Insets | `margins(24px, 22px, 24px, 20px)` | `introSoftPanelsCard` | `SourceFiles/intro/intro.style` |
| Insets | `margins(24px, 22px, 24px, 20px)` | `lockSoftPanelsCard` | `SourceFiles/window/window_lock_widgets.style` |
| Insets | `4px` | `menuSoftItemMargin` | `lib_ui/ui/widgets/widgets.style` |
| Rows | `62px` | `dialogsRowHeight` | `SourceFiles/dialogs/dialogs.style` |
| Rows | `margins(6px, 1px, 2px, 1px)` | `dialogsSoftPanelsRowMargins` | `SourceFiles/dialogs/dialogs.style` |
| Rows | `margins(4px, 1px, 4px, 1px)` | `dialogsSoftPanelsNarrowRowMargins` | `SourceFiles/dialogs/dialogs.style` |
| Rows | `margins(6px, 2px, 6px, 2px)` | `windowFiltersSoftPanelsPill` | `SourceFiles/window/window.style` |
| Rows | `margins(12px, 0px, 12px, 0px)` | `mainMenuSoftPanelsRowMargins` | `SourceFiles/window/window.style` |
| Rows | `margins(11px, 8px, 11px, 8px)` | `msgPadding` | `SourceFiles/ui/chat/chat.style` |

**Elevation.** One line: not built; [V1](../polish-references/v1-depth-edges/README.md) will add its levels here. From `DESIGN.md` the link starts at `polish-references/`.

- [ ] **Step 2: Check the document against the style files**

Put this in `DESIGN.md` too, under a last heading `Checking this list`:

```powershell
$n = 0; Get-Content docs\ui-modernization\DESIGN.md | ForEach-Object { if ($_ -match '^\| `([^`]+)` \| `(\w+)` \| `([^`]+\.style)` \|') { $n++; $line = $Matches[2] + ': ' + $Matches[1] + ';'; if (!(Select-String -Path "Telegram\$($Matches[3])" -SimpleMatch $line -Quiet)) { "MISMATCH $line" } } }; "$n rows checked"
```

Run it from the repository root. Expected: `38 rows checked` and no `MISMATCH`.

- [ ] **Step 3: Write the check record**

`checks/polish-shape-scale.md`, in the form of [the V8 record](../checks/polish-buttons.md): commit, Windows build, scales, how it was checked, then the [check rows](README.md#check-rows-used-by-element-plans). Solid parity and Scale come from Task 1 Step 4. Material and States are the user's look. Contrast is not applicable, since no color changes. RTL is not applicable, as in the [final record](../checks/final.md#matrix). Name what no capture showed: the contact status bar and a real chat list.

- [ ] **Step 4: Update the other documents**

- `README.md`: link `DESIGN.md` and the record under "Working documents".
- `architecture.md`, "Element styling": say that new Soft Panels sizes are picked from `DESIGN.md`.
- `polish-plan.md`: V2's row in "Scope check" and in "Tracking".
- `polish-references/README.md` and the V2 record: built, minimal, with a link to the check record.

The dated records and component references that say 9 px describe what was built then. Leave them.

- [ ] **Step 5: The user's look**

V8's look is also still open, so ask for both at once. In `out\Debug\Lumigram.exe`, focused, in their everyday theme: the search field at rest and focused beside a selected chat row; a pinned message bar; a contact status bar ("Add contact / Block"); the theme editor's samples. Record what they say with the date. The workstream is not done before this.

- [ ] **Step 6: Commit**

```powershell
git add docs/ui-modernization
git commit -m "Added the design token list and the shape scale checks. [skip ci]"
```

## Done when

- No Soft Panels style value is 9 px.
- With the layout off, captures at all four scales match those from before.
- With it on, only corners differ.
- The Step 2 check reports 38 rows and no mismatch.
- The user has looked at it in a real window.

## Not in this plan

- The full scale: boxes at 14, menus at 14 with 10 px items.
- The upstream 9 px corners named under [Differences from the sheet](#differences-from-the-sheet).
- Buttons that keep their own 6 or 8 px corner; the [V8 record](../checks/polish-buttons.md#styles-that-keep-a-6-or-8-px-corner) lists them.
- Any spacing change.
