# Visual polish references

Date: 2026-12-22. Status: every sheet of the table is built and approved by the
user; four later mockups are listed [after the plan](#after-the-plan). The
[polish plan](../polish-plan.md) orders them into workstreams, each with its
own plan.

The [component references](../component-references/README.md) pinned what
each planned component had to build. These sheets come after the plans: the
build is stable, and each sheet shows one way to raise its visual quality, next
to how the app looks today. They follow the same form: a standalone HTML sheet,
its screenshot, and a record of what the sheet pins and what was found while
drawing it.

| ID | Proposal | Reference | Size | Needs from the user |
| --- | --- | --- | --- | --- |
| V1 | Depth and edges | [depth and edges](v1-depth-edges/README.md) | Medium: painting only | Built: two layers and a full chat list container; the highlight was removed after the user's look. [Record](../checks/polish-depth-edges.md) |
| V2 | Shape scale | [shape scale](v2-shape-scale/README.md) | Small: style values | Built: minimal, with the [token list](../DESIGN.md). [Record](../checks/polish-shape-scale.md) |
| V3 | Motion | [motion](v3-motion/README.md) | Medium: one new animation, two curves | Built: the glide at 180 ms and the settling bars, no menu fade. [Record](../checks/polish-motion.md) |
| V4 | Branded surfaces | [branded surfaces](v4-branded-surfaces/README.md) | Medium: three screens | Built: 1A, 2B and 3A. [Record](../checks/polish-branded-surfaces.md) |
| V5 | Ambient color | [ambient color](v5-ambient-color/README.md) | Medium, with a readability risk | Built, without the grain. [Record](../checks/polish-ambient-color.md) |
| V6 | Header and heading | [header and heading](v6-header-heading/README.md) | Small for the header picture | Built: 38 px everywhere. [Record](../checks/polish-header-picture.md) |
| V7 | Icons | [icons](v7-icons/README.md) | Small: 31 folder icons | Built: 1A and 2A. [Record](../checks/polish-rail-icons.md) |
| V8 | Buttons | [buttons](v8-buttons/README.md) | Small for the corner, medium for sizes | Built: option 2, 10 px. [Record](../checks/polish-buttons.md) |

## After the plan

- 2026-12-27: [selected chat on fast clicks](selection-press/README.md), a
  moving mockup of four ways to answer a click. The user chose B, the glide
  that starts on press; it is
  [built](../checks/animation-small.md#glide-on-press-2026-12-27).
- 2026-12-28: [side menu as a floating panel](side-panel/README.md), today's
  menu next to three proposals. The user chose B, the menu floating 10 px
  from every edge at full height; it is
  [built](../checks/navigation-rail.md#floating-main-menu-2026-12-28).
- 2026-12-30: [app name finalists](app-name/README.md), the names Ruho, Lõim
  and Murmuri drawn in the app's screens and in Windows. The user chose Ruho
  on 2027-01-02; the [rename plan](../plans/2027-01-02-rename-ruho.md) lists
  the work.
- 2027-01-01: [raised chat panel](raised-chat/README.md), the chat raised like
  the message field, in three strengths. The user chose both panels raised
  with the background as it was; it is
  [built](../checks/shell-layout.md#raised-panels-2027-01-01).
- 2027-01-02: [app icon for Ruho](app-icon/README.md), the letter R for the
  main icon in three rounds. The user chose G2, a thin glowing line that is
  also a cat; all 20 app icons, the tray icons and the faint letter are
  redrawn with it and wait for the user's look in the app.

## User feedback

- 2026-12-22: after seeing V1 to V7 the user said they like all of the ideas.
  That approves the directions. It does not choose between the options inside
  a sheet, which are listed in the last column above.
- 2026-12-22: the user asked to add a redesign of the buttons: softer, maybe
  smaller, not big and empty. V8 is the reference for it.
- 2026-12-22: for V8 the user chose option 2 with 10 px corners.
- 2026-12-22: the user asked for a high-level implementation plan with these
  references linked. It is the [polish plan](../polish-plan.md).
- 2026-12-23: for V2 the user chose the minimal scale and to keep the token
  list as `DESIGN.md`.

## Where the ideas came from

The user supplied five galleries as examples on 2026-12-22: Scrolltide, Scroll
Shaders, Footer.design, CTA.gallery and Refero Styles. They are collections for
websites, so most of their content does not apply to a native chat window.
What was taken from them:

- Refero Styles publishes product styles as a written token list. V2 does the
  same for the fork's radii and insets, and V1 for elevation. Its Linear style
  describes hairline borders carrying elevation instead of heavy shadows, which
  is the idea behind V1's top highlight.
- Scroll Shaders is a catalog of grain and mesh gradient backgrounds that
  pause off screen and show a still frame under reduced motion. V5 takes the
  background idea and those two rules.
- CTA.gallery and Footer.design collect primary buttons and large-type brand
  moments. V4 applies that to the three screens that introduce the app. Only
  the galleries' category names could be read, not their images.
- Scrolltide's scroll-driven 3D pages have no counterpart here. V3 covers
  motion from the app's own needs instead.

## How the sheets were made

- Each sheet is one HTML file with its styles and script inline. App text is
  drawn in the bundled Open Sans, loaded from `Telegram/lib_ui/fonts`, and V7
  loads the real icon files from `Telegram/Resources/icons`, so the sheets need
  the checkout around them.
- Screenshots were rendered at 100% by headless Chrome on Windows, 1240 px
  wide.
- Colors are the readable mockup's tokens, as in the component references.
  "Today" columns are drawn from the style values unless a caption says
  capture. The one capture is the sign-in start step in V4.
- The sheets use CSS blur to stand in for Acrylic. They do not show how the
  native material composes; judge that in a real window.

## Not drawn

The final record lists two contrast failures that are not material failures:
the main menu icon over a black desktop (2.38:1) and the outgoing bubble's
time and link in the Cozy Blue V2 cloud theme (2.73:1 and 3.17:1). They need
the theme's colors, which are not in the checkout, so no sheet covers them.
