# Viewer Open Prototype Plan (P2)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (used for this plan) or superpowers:subagent-driven-development to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Find out whether the media viewer can start from a photo's place in the chat and return there, without a late first frame, and leave a go or no-go record with frames.

**Architecture:** The chat list leaves, for the next open of that message, a function that answers where its photo is on the screen. The viewer takes it when it shows that message. On the first painted frame it starts one animation that moves the photo from that place to its place in the viewer and fades the viewer's background in. Closing by the user runs the same animation back when the photo is still in view. Everything is behind an experimental option and the "Advanced animations" switch, and only on the graphics-card renderers.

**Tech Stack:** C++20, Qt 6.12 Widgets and QRhi (Direct3D 11 on the test machine), a disposable `-testagent` scenario in the real window that reads the desktop.

**Spec:** the [animation plan](../animation-plan.md), prototype P2.

**Depends on:** [A1](2026-12-24-animation-switch.md).

---

Date: 2026-12-24. Status: done the same day, see the
[record](../decisions/viewer-open.md). The user asked for the plans to be
built one after another without waiting for approval.

## What the user will see

Only with the experimental option "Open photos from their place" on and
"Advanced animations" on: a click on a single photo in a chat opens the
viewer with the photo growing from where it was, while the dark background
fades in, in 200 ms. Escape, the close button or a click beside the photo
sends it back to its place if that message is still in view. With the option
off, which is the default, the viewer is exactly as today.

## Values

| Value | Constant | File |
| --- | --- | --- |
| 200 ms, `anim::easeOutCubic` | `kPlaceDuration` | `SourceFiles/media/view/media_view_overlay_widget.cpp` |
| Option id `viewer-open-from-place` | `Media::View::kOptionOpenFromPlace` | `SourceFiles/media/view/media_view_open_common.cpp` |

## Decided while planning

- **How the place reaches the viewer.** The chat list calls
  `Media::View::SetOpenPlace(id, function)` just before it asks for the
  photo to be opened, and the viewer calls `TakeOpenPlace(id)` when it
  shows a message. The slot holds one entry, is emptied by every show and
  is used only when the message is the same. This keeps the prototype out
  of `window_session_controller.h` and its long rebuild. A version to keep
  would pass the function through the open request.
- **A function, not a rectangle,** so closing can ask again where the
  photo is now. It answers nothing when the message has left the view.
- **Only a single photo of a message** shown by `HistoryView::ListWidget`,
  which is the chat screen of this fork. Albums, videos, profile photos,
  stories and the old chat widget open as today.
- **The photo keeps its proportions.** The picture in a message is cropped
  and rounded; the viewer's is whole. The animation starts from the whole
  photo scaled to cover the message's picture, centred on it.
- **The animation starts at the first painted frame,** not at the click, so
  the time Windows takes to show a full-screen window is not taken out of
  it. How long that is, is one of the questions.
- **A separate animation from the zoom's.** The zoom's rectangle animation
  is stopped by every resize and restarted by every zoom; the open and
  close need their own value, which also drives the background.
- **Closing back to the place only from the user's three ways out.** Every
  other close, such as a session ending, stays instant.
- **Not built: the fade when the message is out of view.** Closing is
  instant there, as today. The roadmap asked for a fade; the viewer has no
  opacity for its content, and a window opacity is a second experiment.
- **The viewer's buttons and caption** appear at once.

## Global Constraints

- The option is off by default and nothing changes with it off.
- The software renderer stays instant.
- No close path may leave the viewer shown: a second close during the
  animation closes at once.
- No comments beyond the allowed reason lines; durations as `constexpr
  crl::time`; nothing pushed.

## Review Focus

- A close that arrives from outside during the closing animation.
- A show of another message during either animation.
- The one-entry slot never serves a message it was not left for.
- With the option off, `contentGeometry()` and the background colours are
  what they were.

## File structure

| File | Change |
| --- | --- |
| `SourceFiles/media/view/media_view_open_common.{h,cpp}` | The option, `OpenFromPlace()`, `SetOpenPlace`, `TakeOpenPlace` |
| `SourceFiles/history/view/history_view_list_widget.cpp` | `elementOpenPhoto` leaves the place |
| `SourceFiles/media/view/media_view_overlay_widget.{h,cpp}` | The animation, the geometry, the user's close |
| `SourceFiles/media/view/media_view_overlay_rhi.cpp`, `media_view_overlay_opengl.cpp` | The background follows the animation |
| `SourceFiles/settings/settings_experimental.cpp` | The option's row |
| `.ai\p2\scenario-viewer.cpp` and scripts (ignored) | The check |
| `docs/ui-modernization/decisions/viewer-open.md` | The record |

## Task 1: The prototype

- [x] **Step 1: The option and the slot** in `media_view_open_common`.
- [x] **Step 2: The chat list leaves the place** for a single photo: the
  media's rectangle on the screen while any of it is inside the list's
  visible part, nothing otherwise.
- [x] **Step 3: The viewer.** `_place`, `_placeId`, `_placeRect`,
  `_placeShown`, `_placePending`; the start in `paint()`; the rectangle in
  `contentGeometry()`; `closeByUser()` for Escape, the close button and the
  click beside the photo; `hide()` stops it.
- [x] **Step 4: The background** in the two graphics-card renderers.
- [x] **Step 5: Build Debug, commit**

```
git add Telegram/SourceFiles/media/view Telegram/SourceFiles/history/view/history_view_list_widget.cpp Telegram/SourceFiles/settings/settings_experimental.cpp
git commit -m "Added a prototype of a photo growing into the viewer."
```

## Task 2: The check and the record

- [x] **Step 1: The scenario.** A made-up chat with one photo of a plain
  strong colour; the real window on the desktop; a click on the photo;
  pictures of the desktop every few milliseconds. In each picture the
  photo's rectangle is found by its colour and compared with the curve;
  the first picture in which the viewer shows gives the delay. Then the
  same for Escape. With the option off the photo is at its final place in
  the first picture that shows the viewer.
- [x] **Step 2: One fresh-reader review.**
- [x] **Step 3: The record** `decisions/viewer-open.md`: the frames, the
  delay to the first frame, the limits, go or no-go. Tracking rows. Commit

```
git add docs/ui-modernization
git commit -m "Recorded the viewer open prototype. [skip ci]"
```

## Not in this plan

- Videos, albums, profile photos, stories.
- The fade for a message that is out of view.
- The software renderer.
