# Viewer open prototype results (P2)

Date: 2026-12-24. Prototype P2 of the [animation plan](../animation-plan.md),
built by the [viewer open plan](../plans/2026-12-24-animation-viewer-open.md).
Build: Debug, tdesktop `111ab39dc5` with the review's fixes after it
(`f1c5ca5a57`).
Windows: 11 Pro, build 26300. Display: 2560 by 1440 at 120 Hz. Interface
scale: 100%. The viewer drew through QRhi on Direct3D 11.

## Decision

**Proposed: go for a version to keep, after the user has looked at it. The
option stays off until then.** This is a proposal, not a user decision. The
roadmap's two questions have answers:

- **Is the first frame late?** No. The viewer's first frame is asked for
  16 to 21 ms after the click without the option and 16 to 23 ms after it
  with the option.
- **Does it work on every renderer?** Only the QRhi renderer was run. The
  OpenGL renderer has the same change but was not run, and the software
  renderer stays instant by design.

What a check cannot answer is how it looks: the pictures below are the
viewer's own surface, not the screen, so the chat showing through the
fading background was never seen. To try it:

1. Settings, Advanced, Experimental settings: turn on "Open photos from
   their place".
2. "Advanced animations" on.
3. Click a single photo in a chat, then press Escape.

## What the prototype does

- A click on a single photo of a message leaves, for that message only, a
  way to ask where the photo is on the screen.
- The viewer opens as today. In its first frame the photo is drawn at its
  place in the chat, scaled to cover the message's picture, and the
  background is clear. Over 200 ms the photo grows to its place in the
  viewer and the background darkens with it.
- Escape, the window's close button and a click beside the photo send the
  photo back the same way, and the viewer closes at the end. A second
  Escape or click during those 200 ms closes at once.
- If the message has left the view, is in a minimised window, or the photo
  was rotated, closing is instant, as today.
- Albums, videos, link previews, profile photos, stories, the viewer in a
  window of its own and the software renderer open and close as today.

![The viewer's surface about 60 ms after the click](images/viewer-open/viewer-60ms.png)

![About 100 ms after](images/viewer-open/viewer-100ms.png)

## Matrix

Checked by a disposable `-testagent` scenario in the real window on the
desktop with a made-up chat holding one photo of a plain colour. The
viewer's window was read as Windows holds it, and the photo's rectangle was
found by its colour. With
"Advanced animations" on 22 checks pass, with it off 18.

| Question | How | Result |
| --- | --- | --- |
| Is the first frame late? | The moment the viewer's window is first asked to draw, three opens each in three runs, nothing reading the window | No: 16 to 21 ms without the option, 16 to 23 ms with it |
| How many frames does the animation get? | The same count over the 200 ms | 14 to 25. In most opens one about every 8.3 ms, which is the display's rate; in some every second one is missed |
| Does the photo follow the curve? | One picture a run at a chosen delay, so reading does not slow the frames | Yes: 13% of the way at 18 ms, 28% at 31 ms, 39% at 40 ms, 54% at 60 ms, 78% at 100 ms, 97% at 150 ms, in place at 230 ms |
| Do its sides move together? | The four sides against a straight path | Yes, within 1% |
| Does the background fade with it? | The colour beside the photo in the same pictures | Yes: 13% of its final value at 18 ms, 55% at 60 ms, 77% at 100 ms |
| Does it return on Escape? | Pictures after Escape | Yes: 63% of the way back at about 55 ms, 99% at 190 ms, the window is gone by 215 to 230 ms |
| Escape before the first frame | Escape sent in the same step as the click | The viewer closes, after the review's fix. Before it the viewer stayed open |
| A link preview's photo | A message with a preview, its photo opened, a picture at 70 ms | It opens at once, after the review's fix. Before it the photo grew out of the whole preview block |
| With the option off | The same pictures | The photo is in place in the first picture that shows the viewer, and the window is gone 9 ms after Escape |
| With Advanced off and the option on | The same run | The same as with the option off |
| The first open after the app starts | The first open of each run | 120 to 150 ms to the first picture, with and without the option: the viewer is being made |
| The chat through the fading background | - | Not seen: the pictures are the viewer's own surface |
| The OpenGL renderer | - | Not run |

## Review

One fresh reader read the change against the viewer's show, hide and paint
code. With the option off it found no path that changes, and no object
that could be used after it is gone. It found two points above minor, and
each was seen to fail in a check before it was fixed:

- **Escape before the first frame was swallowed.** The close started its
  animation, and the first frame then started the opening one over it, so
  the viewer stayed open. A close before the first frame is now instant.
- **A link preview's photo counted as a single photo** and grew out of the
  whole preview block, title and text included. Link previews now open as
  today.

Minor points taken:

- The place left for a message is dropped as soon as the open has been
  asked for, so an open that never reaches the viewer (a passcode lock,
  the external viewer) cannot serve a later one, and the viewer asks the
  option again before using it.
- The viewer in a window of its own, a minimised or hidden chat window and
  a rotated photo open and close as today.
- The QRhi background was faded twice, by its clear colour and by its
  quad; the quad alone does it.

Minor points left for a version to keep:

- A show request that draws nothing would stop a close that is on its way.
  No caller does this today.
- Input during the 200 ms of closing, the first limit below.

## Limits of the prototype

- **The controls and the caption appear at once**, over a photo that is
  still growing.
- **For the 200 ms of closing the viewer still takes input.** Left or
  Right shows the neighbour, which then finishes the move to the first
  photo's place.
- **Closing with the message out of view is instant.** The roadmap asked
  for a fade there; the viewer has no opacity for its content.
- **The message's picture stays in the chat** while the photo leaves it
  and returns, so there are two of it for a moment.
- **The photo starts as the whole picture covering the message's cropped
  and rounded one**, so the first frames show a little more of it at the
  edges, with square corners.
- **Other scales, a second display, the night theme**: not run.

## If it becomes a go

- Pass the place through the open request in place of the one-entry slot.
- Hide the message's picture while the viewer shows it.
- Fade the controls in with the photo.
- Run the OpenGL renderer.
- Decide albums, videos and link previews.
