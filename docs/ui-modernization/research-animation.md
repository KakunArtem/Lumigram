# Animation improvements: research

Date: 2026-12-24. Status: research and proposals; nothing is built. The
user's direction is under [Direction](#direction); everything else is a
finding with its source, or a proposal marked as one. The user chose which
candidates to plan the same day, and the [animation plan](animation-plan.md)
carries that work and its open decisions from here on.

The candidates can be tried side by side on a
[page](animation-references/animation-live.html), described in its
[record](animation-references/README.md).

## Direction

From the user on 2026-12-24, after the [polish plan](polish-plan.md) was
finished:

- Investigate animation improvements.
- Add a toggle that turns advanced animations on or off.
- Think about performance first.
- Two repositories are references:
  [nutlope/hallmark](https://github.com/nutlope/hallmark) and
  [lucasmarkes/hairline](https://github.com/lucasmarkes/hairline). Research
  current trends as well.
- After trying the page: all four groups of [candidates](#candidates), and
  plan everything, with prototypes for the menu, the media viewer and wheel
  scrolling.

Still in force from earlier decisions:

- All motion stays behind "Interface animations", and nothing loops in the
  main window ([polish plan](polish-plan.md#global-constraints)).
- The [V3 motion](plans/2026-12-23-polish-motion.md) the user approved on
  2026-12-23: the selection glide at 180 ms, bars that settle in 150 ms, and
  menus that stay instant. Its sheet's rule is one curve for movement, linear
  for opacity, and no overshoot or bounce.

## Summary

1. **The sources agree on the basics.** Start fast and settle, keep interface
   motion at or under about 300 ms, make closing faster than opening, and do
   not animate what people do constantly or from the keyboard. The app's own
   durations (120 to 240 ms) already fit; many of its curves do not, because
   the engine's default is linear.
2. **Springs are the one real change of the last years, and their value is not
   bounce.** A spring can be redirected in the middle without a jump because it
   keeps its speed. Apple's default spring has no bounce, Material's everyday
   set is almost critically damped, and Hallmark bans bounce on interface
   state. That matches V3's "no overshoot" rule.
3. **Performance is decided by how much is repainted per frame.** Ordinary
   widgets here are painted on the CPU, and the blur behind the panels is
   Windows' own. So the safe kind of animation moves, fades or scales a small
   cached picture; the costly kind repaints a large area or lays out a widget
   again on every frame.
4. **A toggle fits what the other Telegram clients do.** Each of them has finer
   animation switches than Desktop's single "Interface animations". Proposal:
   one new "Advanced animations" switch between off and today's motion.
5. **Nothing in the app reads Windows' own "Animation effects" setting.**
   Following it is cheap and is what other apps do.
6. **The cheapest improvements cost no extra frames:** several existing
   animations run evenly (linear) and only need the settling curve V3 already
   uses. New movement comes second, and the two riskiest ideas (menus and the
   media viewer) need a prototype before any plan.

## The supplied repositories

Both are design guidance, not animation libraries. Neither has a native or
desktop frame budget. Read on 2026-12-24 from their `main` branches.

### Hallmark

An agent skill for building web pages that "look designed, not generated".
Motion is a small part of it: `references/craft.md` section 5,
`references/microinteractions.md`, `references/gates.md` and the token block in
`scripts/theme.mjs`.

| Topic | What it says |
| --- | --- |
| When to animate | Motion needs a job: "Ask what would be lost if it were instant; if nothing, remove it." Most pages have too much motion. |
| Durations | 120 ms (press, color), 220 ms (hover, tooltip, menu), 420 ms (modal, drawer, reveal). |
| Curves | Opening on `cubic-bezier(0.16, 1, 0.3, 1)`, closing on `(0.7, 0, 0.84, 0)`, toggles on `(0.65, 0, 0.35, 1)`; linear only for progress. |
| Closing | 60 to 75% of the opening time. |
| Bounce | None on interface state. A spring only on a declared playful theme, for one control. |
| Stagger | 30 to 50 ms between rows, 500 ms in total at most. |
| What may move | Position and opacity only. Never width, height, margins or padding. |
| Press | A 1 px drop over 120 ms. One hover signal per element. |
| Focus ring | Appears at once, never fades in. |
| Loops | No endless loop except a loader; anything moving for more than 5 s needs a pause. |
| Reduced motion | "A state, not an afterthought": movement becomes a 150 ms fade, and the state still changes. |
| Motion character | One multiplier for all durations: 0.7 (severe) to 1.3 (calm). |

### Hairline

An npm package of line-drawn figures that react to the pointer, with two agent
skills. The transferable parts are in `skills/hairline-create/rules.md` and in
`packages/hairline/src/core/motion.ts` and `stage.ts`.

| Topic | What it says |
| --- | --- |
| Two clocks | A change between items is a timed curve: 700 ms on `(0.32, 0.72, 0, 1)`. Something that follows the pointer is a spring: stiffness 100, damping 18, mass 1. Mixing them up is rejected. |
| Spring code | Small fixed steps (240 per second), a 50 ms limit on one frame's step, and a rest test that snaps to the target. |
| One loop | Every figure shares one frame loop. A figure at rest or off screen does no work, and the loop stops when nothing moves. |
| Hit areas | The pointer is tested against the resting shape, not the moving one, so hover cannot flicker. |
| Stagger | By distance from the pointer, 30 to 60 ms a step, "so it reads as one gesture". |
| Reduced motion | Springs and curves land at once; figures still answer the pointer. |

Its spring is slow for interface use: by calculation it is 90% damped with a
period of about 0.6 s, tuned for an illustration.

### What carries over

- The duration tiers and the closing ratio. They are close to the app's own
  120, 150 to 200 and 240 ms.
- "Position and opacity only", which for this app means "a cached picture
  only" (see [Performance](#performance-rules)).
- The split between a timed curve and a spring.
- One loop that sleeps. The app's engine already works this way.
- A late frame may move an animation only so far. Hairline limits a step to
  50 ms; the V3 glide limits it to 20 ms.

Not taken: page reveals, scroll effects and the figures themselves. They are
about web pages and illustrations.

## Trends

### Windows 11 and Fluent

Sources: [Motion in Windows](https://learn.microsoft.com/en-us/windows/apps/design/signature-experiences/motion),
[Timing and easing](https://learn.microsoft.com/en-us/windows/apps/design/motion/timing-and-easing),
[Page transitions](https://learn.microsoft.com/en-us/windows/apps/design/motion/page-transitions),
[Spring animations](https://learn.microsoft.com/en-us/windows/uwp/composition/spring-animations).

- Durations of 83, 167, 250 and 333 ms: 5, 10, 15 and 20 frames at 60 Hz.
- Entering on `cubic-bezier(0, 0, 0, 1)`; moving between two places on
  `(0.55, 0.55, 0, 1)`; leaving in 167 ms with a fade; a plain fade is 83 ms,
  linear.
- A page going deeper: the old one fades in 150 ms, the new one rises and
  fades in over 300 ms. Closing is half of opening.
- Top-level navigation should fade quickly rather than slide large elements
  ([Fluent 2 motion](https://fluent2.microsoft.design/motion)).
- Springs are described by damping and period; the Windows design team's
  everyday value for position is 0.8 damping.
- Windows publishes no figures for menus, list rows or window opening
  (unverified beyond the tables above).

### Apple

Sources: [Animate with springs](https://developer.apple.com/videos/play/wwdc2023/10158/),
[Meet Liquid Glass](https://developer.apple.com/videos/play/wwdc2025/219/),
[Motion guidelines](https://developer.apple.com/design/human-interface-guidelines/motion),
[reduced motion criteria](https://developer.apple.com/help/app-store-connect/manage-app-accessibility/reduced-motion-evaluation-criteria).

- A spring is a duration and a bounce. "When you're not sure, use a spring
  with bounce 0." Be careful above about 0.4.
- A redirected spring starts from the speed it had. This is the reason to
  use one.
- Avoid motion on interactions that happen often; let people cancel motion.
- Liquid Glass shapes appear by bending light and morph between controls.
  Apple gives no numbers for it, and it depends on a renderer this app does
  not have. Telegram's Android redesign in that style was received badly
  ([9to5Google](https://9to5google.com/2026/02/07/telegram-for-android-redesign-goes-all-in-on-liquid-glass-rolling-out-now/)).
- Reduce Motion replaces movement with "a dissolve, highlight fade, or color
  shift". It does not remove meaningful animation.

### Material 3 Expressive

Source: the spring tokens in AndroidX
([standard](https://github.com/androidx/androidx/blob/androidx-main/compose/material3/material3/src/commonMain/kotlin/androidx/compose/material3/tokens/StandardMotionTokens.kt),
[expressive](https://github.com/androidx/androidx/blob/androidx-main/compose/material3/material3/src/commonMain/kotlin/androidx/compose/material3/tokens/ExpressiveMotionTokens.kt)).

- Two kinds of spring: "spatial" for position and size, which may overshoot,
  and "effects" for color and opacity, which never does.
- Two sets: Standard "for utilitarian UI elements and recurring interactions"
  (damping 0.9) and Expressive for hero moments (damping 0.6 to 0.8). A chat
  client is mostly the first.
- By calculation the Standard position spring settles in about 190 ms.

### Telegram's other clients

How each lets people turn motion off, from their sources:

| Client | Switches for motion | Automatic |
| --- | --- | --- |
| Android ([LiteMode](https://github.com/DrKLO/Telegram/blob/master/TMessagesProj/src/main/java/org/telegram/messenger/LiteMode.java)) | Chat blur, chat scale, delete effect, particles and glass, beside stickers, emoji and video | Battery at 10% or below; presets by device class |
| iOS ([EnergyUsageSettings](https://github.com/TelegramMessenger/Telegram-iOS/blob/master/submodules/TelegramUIPreferences/Sources/MediaAutoDownloadSettings.swift)) | Full translucency, beside autoplay and loops | Battery at 15% |
| Web A ([PerformanceTypeKey](https://github.com/Ajaxy/telegram-tt/blob/master/src/types/index.ts)) | Page transitions, message sending, media viewer, composer, menu animations, menu blur, right column | Three levels |
| Web K ([liteMode](https://github.com/morethanwords/tweb/blob/master/src/helpers/liteMode.ts)) | Animations, motion, blur | Three levels; motion is forced off when the system asks for reduced motion |
| This fork | One "Interface animations" switch for all of it | Windows battery saver |

The iOS client's current spring is, by calculation, critically damped at about
0.27 s ([CAAnimationUtils](https://github.com/TelegramMessenger/Telegram-iOS/blob/master/submodules/Display/Source/CAAnimationUtils.swift)):
a strong settle, not a bounce.

Which signature animations of the mobile and macOS clients Desktop lacks was
not verified from sources. Desktop already has the message flight, reaction
and emoji flights, and the delete effect; see [the inventory](#what-the-app-has-today).

### Craft guidance

Sources: Emil Kowalski ([practical tips](https://emilkowal.ski/ui/7-practical-animation-tips),
[you don't need animations](https://emilkowal.ski/ui/you-dont-need-animations)),
Rauno Freiberg ([Invisible details](https://rauno.me/craft/interaction-design)),
[Vercel's interface guidelines](https://vercel.com/design/guidelines).

- **Frequency decides.** Done a hundred times a day or from the keyboard: no
  animation. Tens of times a day (hover, moving through a list): none or
  very little. Occasional (dialogs, panels, toasts): a normal animation.
- macOS context menus appear without motion because they are used all day.
  This supports keeping this fork's menus instant.
- Press feedback is a scale to 0.97 over 100 to 160 ms.
- Nothing grows from zero: start at 0.9 to 0.97 with a fade, from the place
  that opened it.
- A spinner waits 150 to 300 ms before it shows, then stays at least 300 ms.
- Reduced motion means "fewer and gentler animations, not none".

### Lasting and passing

| Lasting | Passing, or to use sparingly |
| --- | --- |
| A strong settle, 300 ms or less, closing faster than opening | Visible bounce everywhere |
| No motion for constant and keyboard actions | Glass that bends light and morphs |
| Scale and fade from the place that opened it | Long staggered cascades |
| Springs without bounce where motion is redirected or follows the hand | Blur whose strength animates |
| One element carried from one screen to the next | Elastic entrances for routine screens |
| Reduced motion as a fade, and settings that follow the system | |

## What the app has today

From a read of the code on 2026-12-24 at `9eb14c0e8c`. Paths are relative to
`Telegram/`. Rows marked "checked" were read again for this document; the
rest come from one survey pass and should be confirmed by the plan that uses
them. Nothing was measured.

### Engine

| Fact | Consequence | |
| --- | --- | --- |
| One manager drives every animation: `Ui::Animations::Manager` in `lib_ui/ui/effects/animations.cpp`. It stops its timer when nothing animates. | The "one loop that sleeps" pattern is already here. | checked |
| It ticks on a timer of `kAnimationTick`, which is `1000 / st::universalDuration`: 8 ms, about 125 frames a second, not tied to the display. | On a 144 Hz display frames may arrive unevenly. A guess until measured. Also, changing `universalDuration` would change the frame rate. | checked |
| The default curve of `Ui::Animations::Simple::start` is `anim::linear`. | Every animation that names no curve runs evenly. | checked |
| A `Simple` animation of 400 ms or less pauses network processing while it runs (`style::ShortAnimationPlaying` in `core/application.cpp`). | Short one-off animations are protected from network work. An animation that runs long or often must use `Ui::Animations::Basic`. | checked |
| `anim::transition` is a plain function type, and the easing set has no spring and no cubic-bezier helper. | A new curve needs no new machinery. | |
| `Ui::FrameRequester` (`lib_ui/ui/ui_frame_requester.*`) asks the window for a frame in step with the display. Only the kinetic scroller uses it. | A display-driven clock exists if measurement asks for one. | checked |
| `ElasticScroll` (`lib_ui/ui/widgets/elastic_scroll.cpp`) has a critically damped spring that starts from the scroll speed. | The best base for a shared spring. | checked |
| `Ui::SelectionGlide` (V3) can be redirected and lets one late frame move it on by at most 20 ms. | Worth making general. | checked |
| Restarting a `Simple` animation continues from its current value but drops its speed. | Redirected motion has a visible kink today. | |

### Switches

| Fact | |
| --- | --- |
| `anim::Disabled()` is the global off state. `PowerSaving::kAnimations` ("Interface animations") feeds it. | checked |
| `PowerSaving` has 11 flags (`ui/power_saving.h`), stored as one number. A set flag means the effect is off. | checked |
| Windows battery saver forces every flag on through `PowerSaving::SetForceAll`, unless "Save Power on Low Battery" is off. | checked |
| The settings box is `Settings::PowerSavingBox` (`settings/settings_power_saving.cpp`), opened from "Battery and Animations". It already adds one switch row under its checkboxes. | checked |
| Nothing reads Windows' "Animation effects" setting: no `SPI_GETCLIENTAREAANIMATION` and no `UISettings` anywhere under `Telegram/`. | checked |
| The fork's own switches (Soft Panels, transparency, ambient color) are stored as named preferences, not as `PowerSaving` flags. | |

### Existing transitions

| Transition | Today | Repaints per frame |
| --- | --- | --- |
| Opening a chat or section (`Window::SlideAnimation`) | 240 ms, `easeOutCirc`, two cached pictures | The whole section |
| Dialogs and layers (`Ui::LayerStackWidget`) | 200 ms; the dialog's opacity is linear | The whole window body |
| Menus (`Ui::PopupMenu`) | Open 200 ms, close 150 ms; **instant with transparency in menus** | The menu |
| Bars and unfolding sections (`SlideWrap`) | 150 ms, settling under Soft Panels (V3) | The bar, and a new layout of what is around it |
| Tabs and sliders (`Ui::DiscreteSlider`) | Per style, about 150 ms, linear | The strip |
| Jump-to-bottom and other corner buttons | 150 ms, linear | The button |
| Selected chat and folder | 180 ms glide (V3) | The rows between old and new |
| Pinned chat reorder | 200 ms, `sineInOut` | The moved rows |
| New and sent messages | 150 ms reveal; the text flight is 280 ms | The new rows |
| Send button state | 120 ms, linear cross-fade | The button |
| Toasts | Fade 200 ms in, or slide 160 ms; linear | The toast |
| Media viewer | The survey found no opening or closing transition | - |
| Mouse wheel scrolling | The survey found no smoothing | - |

`DiscreteSlider` also delays the action of a tab click until its animation
ends (`_callbackAfterMs`, checked), so a longer tab animation would make tabs
slower to respond.

### Drawing

- Chat history, chat list, settings and dialogs are painted by `QPainter` on
  the CPU. The graphics card only puts the result on screen. It draws content
  itself in calls, the media viewer and the delete effect.
- The blur behind panels and menus is Windows' own (DWM). The app does no
  blur work there, and a window with that backdrop is frosted at its full
  size at once. This is why menus with transparency cannot grow open
  ([popup Acrylic record](decisions/popup-acrylic.md)).
- The app's own blur code runs on the CPU.
- Pictures of widgets for transitions are taken on the main thread
  (`Ui::GrabWidget`); the fork's rules for them are in the
  [grab audit](checks/grab-audit.md).

## Performance rules

Proposals, drawn from the findings above. A frame has 16.7 ms at 60 Hz,
8.3 ms at 120 Hz and 6.9 ms at 144 Hz.

1. **Animate a picture, not a widget.** An advanced animation moves, fades or
   scales a cached picture, or repaints one small fixed area. It never lays a
   widget out again on each frame.
2. **Keep the repainted area small.** Nothing new repaints the whole window
   or a whole panel per frame. The transitions that already do (opening a
   chat, dialogs) get no longer and no heavier.
3. **Never move, resize or fade the frosted surfaces themselves.** Content
   moves inside them.
4. **No blur whose strength changes.** If blur is ever used in a transition,
   it is one picture blurred once and faded in.
5. **No loops.** Every animation ends, as the polish plan already requires.
6. **One late frame cannot eat an animation.** The shared helper limits the
   step, as the glide does.
7. **Springs run on `Ui::Animations::Basic`,** so a long settle never holds
   network processing.
8. **The state changes first; motion catches up.** A chat opens at once and
   the highlight follows, as in V3. No action waits for an animation.
9. **Measure before and after, in a Release build without link-time
   optimization.** A Debug build is too slow to judge. The harness already
   has a clocked animation helper (`test/test_animation_clock.*`) and a frame
   interval probe (`test/test_widget_stress*`).
10. **Advanced animations switch themselves off** with "Interface animations"
    off, under battery saver, and when Windows' "Animation effects" is off.

A budget to hold each new animation to, as a starting proposal: the paint of
one animated frame takes no more than 4 ms in a Release build at 100% scale,
so that 120 Hz stays reachable. V3's check found the whole chat list painting
in 5 to 8 ms in a Debug build.

The timer question (8 ms ticks against the display's own rhythm) is left
alone until a measurement on the user's display shows uneven frames. It
touches every animation in the app.

## The toggle

Proposal. Three levels, of which the app has two today:

| Level | What moves | Chosen by |
| --- | --- | --- |
| Off | Nothing | "Interface animations" off, or battery saver |
| Standard | Everything the app animates today, V3 included | "Interface animations" on |
| Advanced | Standard, plus the new movement of this work | A new switch, "Advanced animations" |

- **Storage:** a named preference like the fork's other switches, not a new
  `PowerSaving` flag. A flag would take the next free bit of a number
  upstream also extends, so a later upstream flag would collide with stored
  values.
- **Where:** a switch row in the "Battery and Animations" box, under
  "Interface animations", greyed while that is off.
- **One question for the code:** a single function answers "is advanced on",
  and combines the preference with `anim::Disabled()`, battery saver and the
  Windows setting. `lib_ui` gets the answer pushed to it, the way it gets
  `anim::SetDisabled` today.
- **Windows' "Animation effects" off** turns Advanced off and leaves Standard
  to the app's own switch. It is read with `SPI_GETCLIENTAREAANIMATION` and
  read again when Windows reports a settings change; Chromium does the same
  ([animation_win.cc](https://chromium.googlesource.com/chromium/src.git/+/HEAD/ui/gfx/animation/animation_win.cc)).
- **It applies at once,** with no restart, as "Interface animations" does.
- **With the switch off the app behaves exactly as it does today.** That
  gives every plan a parity check.

## Candidates

Proposals, ordered by cost. "Today" comes from the inventory above.

### No extra frames: curves and timing

These keep each animation's duration and only change how it is paced, as V3
did for bars.

| Candidate | Change |
| --- | --- |
| Tabs and sliders | The settling curve in place of linear, same duration |
| Corner buttons | The settling curve, with a small scale from 0.9 |
| Toasts | The settling curve; leaving faster than arriving |
| Dialog opening | The settling curve for the dialog's fade; closing at about two thirds of opening |
| Animated scroll to a message | `HistoryWidget::animatedScrollToY` computes a curve for long jumps and then does not use it (from the survey; confirm before changing) |

The app's `anim::easeOutQuint` is close to the strong settle Hallmark and
Fluent both use, and `anim::easeOutCubic` is V3's curve, so no new curve is
needed to start.

### Small and cheap: new movement on small areas

| Candidate | Movement | Repaints |
| --- | --- | --- |
| A shared spring helper | No bounce, keeps its speed when redirected, limited late frames. Built from `ElasticScroll`'s spring and the glide. | - |
| Glide for other selected pills | The V3 glide for sub-tabs and similar pills | The strip |
| Press feedback on soft buttons | Scale to 0.97 over 120 ms, where no ripple already answers | The button |
| Badges and the jump button's counter | A short scale when a count appears | The badge |
| Reply and edit strip above the message field | Slides in over 150 ms; appears at once today | The strip and the field |

### Larger: needs a measurement first

| Candidate | Movement | Risk |
| --- | --- | --- |
| Dialog opening with scale | The dialog's picture from 0.96 to 1 with the fade | The window body is already repainted per frame; scaling a picture smoothly adds to it |
| Chat list rows changing places | A row that jumps to the top slides there | Rows are painted one by one; needs cached rows |
| Opening a chat | A shorter move with a fade, in place of the 240 ms slide | The most expensive frames in the app; it must get cheaper, not richer |

### Prototype before any plan

| Candidate | Open question |
| --- | --- |
| Menu items fading in over the frosted menu | Whether content can animate inside a native-backdrop popup without flicker; open since V3. The frequency rule argues for leaving menus instant. |
| A photo growing into the media viewer | The viewer is a separate full-screen window with its own renderers; whether it can start from the picture's place in the chat is unknown. |
| Smooth mouse wheel scrolling | Repaints the history on every frame on the CPU, and adds delay to the wheel. A separate investigation. |

### Not proposed

- Bounce, elastic entrances and staggered cascades.
- Glass that bends light, and blur that animates.
- Hover fades on chat rows, and animation of anything opened from the
  keyboard: both fail the frequency rule.
- Longer versions of the animations that repaint large areas.

## Suggested order

1. **Measure.** Frame times of today's main transitions in a Release build
   on the user's display, to set the budget and answer the timer question.
2. **The switch and the helper.** The preference, its settings row, the
   Windows setting, the "is advanced on" function, and the spring helper.
3. **Curves and timing,** which cost nothing per frame.
4. **Small new movement,** one candidate at a time, each measured.
5. **The larger candidates and prototypes,** each with its own go or no-go.

As with the polish work, the user tries the movements side by side on the
[try-it page](animation-references/README.md) before choosing, and each part
gets its own plan in `plans/`.

## Decisions for the user

Each has what this document assumes until answered.

| Decision | Assumes |
| --- | --- |
| Is "Advanced animations" on or off at first? | On, because it switches itself off under battery saver and with Windows' setting |
| Do the free curve changes follow the new switch or the Soft Panels layout? | The Soft Panels layout, as V3's bar change does; only new movement follows the switch |
| Does Advanced also need the Soft Panels layout on? | Yes, so that the layout switched off stays exactly upstream |
| Bounce: stay with "no overshoot"? | Yes |
| Menus: stay instant? | Yes, unless the prototype is asked for |
| Which candidates to build | Answered on 2026-12-24: all four groups, with prototypes for the menu, viewer and wheel scrolling |
| In what order | The order above; see the [animation plan](animation-plan.md) |
| What display refresh rate to measure on | The user's own display |

## Not verified

- Whether each existing transition is as the survey read it, apart from the
  rows marked checked.
- Any timing or cost. Nothing was run.
- Windows' own timings for menus, list rows and windows; Apple's numbers for
  Liquid Glass; why Google moved to springs (secondary sources only).
- Which animations of Telegram's other clients Desktop lacks.
- Whether the fork's material falls back correctly when Windows' Energy
  Saver turns transparency off
  ([Energy Saver](https://learn.microsoft.com/en-us/windows-hardware/design/component-guidelines/energy-saver)).
