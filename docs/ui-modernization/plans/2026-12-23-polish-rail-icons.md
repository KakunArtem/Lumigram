# Rail Icons Implementation Plan (V7)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Under Soft Panels, the folder column shows line icons in place of filled ones.

**Architecture:** 31 new SVG files on Telegram's own 36 px icon canvas and one style entry for each. `Ui::LookupFilterIcon` answers from a second table when the layout is on, so every place that draws a folder's icon at this size follows, and no caller changes.

**Tech Stack:** SVG through `QSvgRenderer`, `.style` icons, C++20; a disposable `-testagent` overlay for captures.

**Spec:** the [V7 record](../polish-references/v7-icons/README.md) and the [polish plan](../polish-plan.md), workstream 7.

**Visual reference:** [line weight](../polish-references/v7-icons/choice-weight.png), [the open folder](../polish-references/v7-icons/choice-selected.png), [the whole set](../polish-references/v7-icons/icon-set.png).

**Depends on:** nothing. `lib_ui` does not change.

Date: 2026-12-23. Status: built on 2026-12-23 with
1A and 2A, the user's choices ([checks](../checks/polish-rail-icons.md)),
and approved by the user the same day.
Written against tdesktop `b23fe849b2`.

## Choices for the user

The user chose **1A and 2A** on 2026-12-23.

| # | Question | Chosen | Other |
| --- | --- | --- | --- |
| 1 | How heavy are the lines? | 1A: 2 px | 1B: 1.7 px |
| 2 | How does the open folder look? | 2A: filled, today's icon | 2B: a line, like the rest |

- **1A** matches icons already in this column: Telegram's eight settings
  shortcuts are lines of 2 px on the same canvas. It is also clearer at 100%
  scale.
- **2A** marks the open folder by shape as well as color.

## What the code showed

- **The count of 39 was two sets.** 31 icons for folders and "Edit", and eight
  settings shortcuts, `section_*.svg`, which are lines already. Only the 31
  are drawn. "Edit" was close to a line; it is redrawn so its weight matches.
- **The 18 px shapes cannot be reused.** They are the same files, filled.
- **All 31 are drawn**, not three samples, so the user judges the real set.

## What the user will see

| Place | Icon |
| --- | --- |
| Folder column | Lines; the open folder is filled |
| Icon picker when editing a folder, folder list in settings, "Add to folder" menu | Lines |
| Folder tabs above the chat list | As today: at 18 px the lines are 1 px and look weak |
| White icon on the blue circle when editing a folder | As today |
| Picture of the folder column in a shared folder's box | "All chats" is a line; the shared folder stays filled |
| Optional favorite button in the column | Lines |
| Settings shortcut, main menu button | As today |
| A folder with its own emoji as the icon | As today |

The column shows only with folders, and only with "Tabs on the left" chosen in
Settings, Folders.
Without folders this change is not visible.

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- With "Use Soft Panels layout" off, captures are identical.
- Icon colors do not change: `sideBarIconFg` and `sideBarIconFgActive`, held
  at 3:1 by C3.
- Canvas 36 by 36, drawing within 7 to 29, round ends and joins, white, no
  gradients or masks.
- The Debug app is `out\Debug\Lumigram.exe`; its build target is `Telegram`.
  If it is running, ask the user to close it. Never stop it yourself.

## Review Focus

- **An icon and its folder do not match.** The table is read by position. A
  missing or swapped row shows a wrong icon, or the wrong emoji is saved for
  the folder. Pinned by Task 1 Step 1.
- **A badge over the icon.** The button cuts the badge's outline out of a
  cached icon. A line must not leave a stray piece beside it. Pinned by Task 1
  Step 4.
- **A locked folder,** icon only, with the lock on the icon's corner. Pinned
  by Task 1 Step 4.
- **100% scale.** Thin gaps can close, as in the ball, the flower and the
  briefcase. Pinned by Task 1 Step 4.
- **The glide between folders.** The icon switches at once while the highlight
  moves, as its color does today. With 2A its shape switches too. Pinned by
  Task 2 Step 2.

## Task 1: The icons

**Files:**

- Create: `Telegram/Resources/icons/folders/svg/line_<name>.svg`, 31 files,
  with the names of `folders_<name>.svg`
- Modify: `Telegram/SourceFiles/ui/filter_icons.style`, `ui/filter_icons.cpp`
- Added after the review: `ui/controls/filter_link_header.cpp`,
  `window/window_filters_favorite.cpp`

**Interfaces:**

- Consumes: `Ui::Material::SoftPanels()`.
- Produces: `st::foldersLine<Name>`; `LookupFilterIcon` keeps its signature.

- [x] **Step 1: Write the failing checks** in a copy of the `.ai\motion`
  overlay, which has made-up folders. With the layout on, for every
  `FilterIcon`: `LookupFilterIcon(icon).normal` is not the icon the layout-off
  run gives, its size is 36 by 36 at 100%, and its `emoji`, `tabs` and
  `userpic` are the same as with the layout off. Paint each one and compare it
  with its own SVG file, so a swapped row fails. Run them: they fail.

- [x] **Step 2: Add the files and styles.** Export the drawings from the sheet
  with the chosen line. Style entries follow the shortcuts':

```style
foldersLineCat: icon {{ "folders/svg/line_cat-36x36", sideBarIconFg }};
```

  With 2B add `foldersLineCatActive` in `sideBarIconFgActive` as well.

- [x] **Step 3: Choose the table.** Beside `kIcons`, a list of the line icons
  in the same order. `LookupFilterIcon` builds the second table once, by
  copying `kIcons` and replacing `normal`, and with 2B `active`. It returns that table when `SoftPanels()` is on.
  `LookupFilterIconByEmoji` keeps reading `kIcons`.

- [x] **Step 4: Build, run, look.** The checks pass. Capture the column with
  every icon, day and night, at 100%, 125%, 150% and 200%, normal and open,
  with a badge, locked, and icons only; also the picker, the folder list in
  settings and the menu. With the layout off everything is identical to
  before.

- [x] **Step 5: Keep the change** for the user to commit: "Drew the folder
  icons as lines under Soft Panels. [skip ci]".

## Task 2: Review, record and the user's look

- [x] **Step 1: Independent review** of the change by a fresh reader.
- [x] **Step 2: The glide.** Capture the column in the middle of a move
  between two folders.
- [x] **Step 3: Clean build** without the overlay, then
  `checks/polish-rail-icons.md` with before and after pictures; update the
  polish plan, the references and `README.md`.
- [x] **Step 4: The user's look**, with the pictures of how it should look.

## Not in this plan

- The rest of Telegram's icons. Most are lines already.
- The filled send button.
- Topic tabs beside a forum, which draw `foldersAll` directly.
