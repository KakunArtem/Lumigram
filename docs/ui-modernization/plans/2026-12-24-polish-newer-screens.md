# Newer Screens Without Solid Blocks, Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (suggested for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Parts of the window that were added or found after the panels became see-through stop painting a solid block on them: News, the line of a forum's last topic, "search in", and the moving pictures of the chat list.

**Architecture:** Nothing new. Each fill goes through `Ui::Material::PaintSurface`, which paints the old color when the material is off, and an opaque widget uses `SetOpaquePaint`.

**Tech Stack:** C++20, Qt 6 Widgets; a disposable `-testagent` overlay for captures.

**Spec:** [the audit of opaque painting](../checks/opaque-paint-audit.md).

Date: 2026-12-24. Status: built, reviewed and [checked](../checks/polish-newer-screens.md);
approved by the user on 2026-12-24.

## The go

On 2026-12-24 the user asked, before the night, to continue without questions
and "run all other parts of the plan also". They approved the look later that day.

## What stays solid, and why

- **The list of a community's chats** is shown in a box, and boxes are solid.
- **The "Connecting" pill** floats over rows and must be readable on them.
- **Photos, video and the player** are content.

## Global Constraints

- All [ground rules](README.md#ground-rules) and the polish plan's
  [global constraints](../polish-plan.md#global-constraints).
- `PaintSurface` replaces what is under it, so it is never used on a painter
  with an opacity or over something that must stay visible.

## Task 1: Chat list

**Files:** `dialogs/dialogs_inner_widget.cpp`, `dialogs/dialogs_archive_slide.cpp`, `dialogs/ui/dialogs_message_view.cpp`, `dialogs/ui/chat_search_in.cpp`, `dialogs/ui/dialogs_top_bar_suggestion_content.cpp`

- [x] The last topic's line gets the hover color of a row instead of a solid
  one; its cached corners are dropped when the material turns on or off.
- [x] The pictures of a removed row and of the archive band are taken without
  a background.
- [x] "Search in" and the place kept for a suggestion paint the panel.

## Task 2: News

**Files:** `dialogs/dialogs_news_*.cpp`, `dialogs/ui/dialogs_news_row.cpp`, `ui/widgets/sliding_tabs.{h,cpp}`

- [x] The section, its bar, rows, cards and blocks paint the conversation
  panel; a row under the mouse gets the hover color.
- [x] The fades under the tab strip and the Save button.
- [x] Changing a tab slides see-through pictures.

## Task 3: Checks

- [x] Captures day and night, at 100% and 200%, without transparency and with
  the layout off.
- [x] Independent review, a clean build, the audit and the trackers updated.
