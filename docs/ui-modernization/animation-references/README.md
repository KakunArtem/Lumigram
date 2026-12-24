# Animation candidates: try-it page

Date: 2026-12-24. Status: tried by the user the same day, who chose all four
groups, with prototypes for the three cards of group 4. Nothing is built; the
[animation plan](../animation-plan.md) orders the work. The page draws the
candidates of the [animation research](../research-animation.md#candidates);
no app code changed.

## Files

- [Try it](animation-live.html): standalone, needs the checkout for the font.
  16 cards in the research's four cost groups. Each card shows one candidate
  twice, today and new, and both sides act together.
- [Still picture](animation-live.png), rendered at 100% by headless Chrome on
  Windows, 1240 px wide. Every movement is frozen one third of the way, and
  the springs at 60%.

## Controls

| Control | What it does |
| --- | --- |
| Play all, and Play on a card | Runs the card's actions on both sides |
| Watch at | Real speed, or 5 times slower |
| Animations | Off, Standard or Advanced: what the proposed switch would do. With Standard the new side of groups 2 to 4 behaves like today. With Off nothing moves. |
| Day, Night | The two mockup palettes |
| Spring (on its card) | No bounce, as proposed, or a slight bounce to compare |

## Cards

"Today" is drawn from the code where the last column says so. "New" is always
a proposal.

| Group | Card | Today | New | Today's source |
| --- | --- | --- | --- | --- |
| 1 | Tabs and sliders | Even pace, 150 ms | Settling curve, 150 ms | `Ui::DiscreteSlider` names no curve, so it is linear |
| 1 | Jump-to-bottom button | Slides up evenly, 150 ms | Settling curve, scale from 0.9 | `CornerButtons::updatePositions`, `historyToDownDuration` |
| 1 | Toasts | Fades in 200 ms, out 1000 ms | Rises 8 px in 200 ms, leaves in 160 ms | `defaultToast` in `widgets.style` |
| 1 | Dialogs | Even fade, 200 ms both ways | Settling fade, closing in 130 ms | `LayerStackWidget::BackgroundWidget` |
| 1 | Scrolling to a message | `sineInOut`, 240 ms | `easeOutCubic`, 240 ms | `HistoryWidget::animatedScrollToY` |
| 2 | A spring for redirected movement | The V3 glide, started again in the middle | A spring that keeps its speed | `Ui::SelectionGlide` |
| 2 | Glide for other pills | Jumps | 180 ms glide | - |
| 2 | Press feedback | The tint changes | The tint, and a scale to 0.97 in 120 ms | - |
| 2 | Badges | Appear at once | Scale from 0.8 with a fade, 150 ms | - |
| 2 | Reply strip | Appears at once | Slides open in 150 ms | The V3 record |
| 3 | Dialogs with a scale | The settling fade of group 1 | The same, growing from 0.96 | - |
| 3 | Chats changing places | Jumps | Slides in 200 ms | Not checked in the code |
| 3 | Moving to another screen | The new screen slides the full width while fading in; the old one shifts aside; 240 ms | The old one fades in 100 ms; the new one moves 24 px and fades in over 200 ms | `Window::SlideAnimation` |
| 4 | Menu items over a frosted menu | Appears at once | The menu at once, its items fading in over 120 ms | `PopupMenu::startShowAnimation` |
| 4 | A photo growing into the viewer | The viewer appears at once | Grows from the message in 250 ms, returns in 170 ms | The survey found no transition |
| 4 | Smooth mouse wheel scrolling | Jumps by a step | Glides to the step on a spring | The survey found no smoothing |

## How it is drawn

- One HTML file with its styles and script inline, in the mockup's colors and
  the bundled Open Sans, like the [V3 page](../polish-references/v3-motion/README.md).
  The scenes are simplified pieces of the window: judge the movement, not the
  look.
- The curves are the app's own: `easeOutCubic`, `easeOutCirc`, `sineInOut`
  and linear, written out in the script.
- The spring is critically damped at 28 radians a second (stiffness about
  780 for a mass of 1), and 30 for the wheel. "Slight bounce" lowers the
  damping to 0.65. These are starting values, not measured ones.
- A timed curve that is started again goes on from where it is and forgets
  its speed, as `Ui::Animations::Simple` does. That is the kink the spring
  card shows.
- The page follows two of the research's rules itself: one frame loop that
  stops when nothing moves, and a late frame that counts for 50 ms at most.

## Differences from the app

- A toast stays for about 1.5 s here, shorter than in the app.
- On "Moving to another screen" the old screen shifts by 14% of the width; the
  app shifts it by 100 px of a much wider area.
- The frosted menu uses CSS blur in place of Acrylic. Whether its items can
  fade over the real backdrop is the open question of that card.
- The page says nothing about cost. A movement that looks fine here may still
  repaint too much in the app; groups 3 and 4 are ordered by that risk.
- Switching a chat in the normal layout has no transition in the app. The
  "another screen" card is about going forward and back, as to a profile.

## Needs from the user

- Which candidates to build: answered, all of them, group 4 as prototypes.
- Whether the spring stays without bounce.
- Whether menus stay instant.
- Values that feel wrong: each duration can still change.

![Animation candidates, one third into each movement](animation-live.png)
