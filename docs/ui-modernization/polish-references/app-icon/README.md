# App icon for Ruho: reference

Date: 2027-01-02. Status: the user chose G2, "Soft ears", the same day. All
20 app icons, the tray icons, the Microsoft Store pictures and the faint
letter are redrawn and rendered; no build has run with them yet, so they wait
for the user's look in the app. Index:
[visual polish references](../README.md).

With the [rename to Ruho](../app-name/README.md) the user asked for new
icons: "create new icons, use not thesame style. Make it a bit thinner, all
other icons can be redrawn as is. But we need to work on main one a bit
more".

## Files

- [Before and after](before-after.png): every icon, the tray icons and the
  faint letter, old next to new.
- [One page](options.html) with all the option sheets, picked by the address
  ending: `#options`, `#weights`, `#places`, `#cat`, `#catplaces`, `#cat2`
  and `#cat2places`. Standalone. It draws each option with the main icon's
  own tile, glows and gradient.
- Pictures at twice the size, by round:
  - First: [six letters](options.png), [in place](places.png) and
    [how thin](weights.png).
  - Second: [option F as a cat](cat.png) and [in place](catplaces.png).
  - Third: [changes to F4](cat2.png) and [in place](cat2places.png).

![Every icon before and after](before-after.png)

## The rounds

| Round | Drawn | The user's answer |
| --- | --- | --- |
| 1 | Today's L and six ways to build an R: A Classic, B Open bowl, C Lower case, D Foot, E Panel bowl, F Line. F is a different material, a thin glowing line in place of the frosted shape. | "I like F and can we try to combine it with sometime of mascot? Maybe cat ears and tail" |
| 2 | F with a cat added in steps: F1 Tail, F2 Ears, F3 Ears and tail, F4 Ears, tail and eyes, F5 Ears on the tile. | "I like F4, let's do one more round from it" |
| 3 | Six changes to F4, one at a time: G1 Ears on the head, G2 Soft ears, G3 Happy eyes, G4 Small eyes and whiskers, G5 Long curled tail, G6 Heavier line. | "let's do g2" |

![The third round: six changes to F4](cat2.png)

## The chosen mark

G2 is the letter R drawn as one line, 62 wide on the icon's 1024 grid, where
the L was 190. The line is also a cat: two rounded ears on top, the bowl as
the head with two round eyes, and the leg curling up as a tail. In the main
icon the line glows and runs from cyan to violet on the graphite tile.

At 32 px and below the icon uses its small drawing: the line is 1.9 times as
thick, the eyes are left out and the ears fill in.

## Where it was written

| Place | Files | How |
| --- | --- | --- |
| Main icon | `Telegram/Resources/art/icon.svg` and `icon_small.svg` | The line itself, with its glow, shadow, inner light, grain and edge highlight. |
| The 19 picker icons | `Telegram/Resources/art/app_icons/*.svg` | The same cat as a filled shape in place of the L, so each style keeps its own colors, shadow, glow and glass edge. |
| Tray, default | `Telegram/Resources/icons/tray_monochrome*.svg`, written by `Telegram/build/tray_icons.ps1` | The tile outline with the cat R inside, as thick as the outline. |
| Tray, Spark and Script | `tray_spark.svg`, `tray_script.svg` | Drawn by hand as one line each. |
| No chat open | `Telegram/Resources/icons/brand_letter.svg` | The cat with its eyes, in the same 65 by 72 box. |
| Start screen, About box, Microsoft Store | PNG and ICO files | Rendered from the SVG files by `Telegram/build/app_icons.ps1`. |

## Proposals, not decisions

The user chose the main icon. These parts of the other icons are this
document's own and were not shown before they were written:

- **Line weight of the other styles.** Paper, Spark and Bloom use a line of
  74, Flat and Glass 84; their small drawings use 120 and 126. They are
  thicker than the main icon's 62 because a plain white line has no glow to
  carry it.
- **Script has no cat.** It was a handwritten ℓ in one stroke and is now a
  handwritten R in one stroke, slanted as before.
- **Spark's dot** sits above the bowl, right of the right ear, the only free
  corner of the R.
- **The tray R** is left of the tile's middle, so the unread dot at the top
  right never touches it. The dot's place in the code is unchanged.
- **At 16 px** the ears are a small bump and the eyes are gone; the icon
  reads as a rounded R.

## The user's choice

- 2027-01-02: F from the first round, with a cat: "Maybe cat ears and tail".
- 2027-01-02: F4 from the second round.
- 2027-01-02: "let's do g2".
