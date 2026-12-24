# Menu item fade prototype results (P1)

Date: 2026-12-24. Prototype P1 of the [animation plan](../animation-plan.md),
built by the [menu fade plan](../plans/2026-12-24-animation-menu-fade.md).
Build: Debug, `lib_ui` `b07e8911` with the review's fix after it, and
tdesktop `eb5485e819`. Windows: 11
Pro, build 26300. Display: 2560 by 1440 at 120 Hz. Interface scale: 100%.

## Decision

**No-go for now, by the roadmap's default: the option stays off.** The
prototype does what was asked and costs nothing, but the question that
decides it, whether 120 ms still feels instant on a menu opened many times
a day, is not one a check can answer, and the first frame on the real
screen could not be captured. The prototype stays in the build behind its
option so the user can try it:

1. Settings, Advanced, Experimental settings: turn on "Fade menu items in".
2. "Advanced animations" on, transparency on, frosted menus on.
3. Right-click a chat in the list.

After the user's look it is either turned on for good or removed.

## What the prototype does

- The frosted menu window appears at once, as today.
- The menu takes a picture of its items alone, on a transparent ground,
  hides the items for 120 ms and paints the picture over its own fill,
  fading in and rising 8 px, the rise a toast uses.
- At the end the real items are shown in the same step, before the next
  paint.
- A submenu opened from the keyboard stays instant. Closing stays instant.
- Menus that are not frosted, such as a message's menu with the reaction
  strip, keep their own animation.

![The items about 20 ms after the menu opened](images/menu-item-fade/menu-20ms.png)

![About 60 ms after](images/menu-item-fade/menu-60ms.png)

![Settled](images/menu-item-fade/menu-settled.png)

## Matrix

Checked by a disposable `-testagent` scenario in the real window on the
desktop, transparency on, with a menu of five items. Twelve checks pass
with Advanced on and twelve with it off.

| Question | How | Result |
| --- | --- | --- |
| Do the items fade and rise as designed? | Frames at 20, 60, 100 and 160 ms against the curve | Yes: the items are at 42%, 88%, 99% and 100%, and each frame differs from the model by under 0.05 of one colour level |
| Is the menu's fill there in every frame? | Fill pixels at the top and the side of every frame | Yes |
| Is there a jump at the end? | The frame after the fade and the settled menu against the menu with the option off | No: they are equal |
| Does a menu hidden on the way keep its items? | Hidden at 40 ms, then opened with the option off | Yes |
| Does opening take longer? | The time of the call that opens the menu, six times each | No: 3.4 ms with the option and 3.4 ms without |
| Does a submenu left during its fade leave the menu usable? | The pointer opens a submenu, Left closes it at once, then Escape | Yes, after the review's fix: the menu closes. Before it the menu stayed open |
| With Advanced off | The same frames | Every frame is the settled menu: the option does nothing |
| An empty first frame | By construction | Yes, one: the menu is painted before it is shown, with the items at zero. The items are at 42% about 20 ms later |
| Flicker on the real screen | Captures of the desktop while the menu opened | Not answered: the captures showed no difference between moments, also where the menu's own frames differ, so they do not see what the compositor shows |
| A visible delay | - | For the user: the items are a picture for 120 ms, so they do not take the pointer or show a highlight until it ends |

## Review

One fresh reader read the change against the menu's whole show and hide
code. With the option off it found no path that changes. With it on it
found one point above minor:

- **A submenu hidden during its 120 ms never told its parent.** The menu
  kept an old rule, "do not tell the parent while the opacity animation
  runs", which a frosted menu never met before. Sweeping the pointer over
  an item with a submenu left the highlight stuck, and Left or Escape
  within the 120 ms left the menu deaf to the keyboard. A check opened a
  submenu by the pointer, closed it with Left and pressed Escape: the menu
  stayed open. The rule now skips frosted menus, and the menu closes.

Minor points taken: an emptied menu opened again during the fade shows its
items.

Minor points left for a version to keep:

- The fade's clock starts before the window is shown. Opening takes 3.4 ms
  in all, so at most that much of the 120 ms is lost.
- A change of palette, of the items or of the menu's size during the
  120 ms shows the old picture until the fade ends.
- A submenu opened from the keyboard takes its picture and drops it.

## Limits of the prototype

- **A top menu opened from the keyboard fades too.** Only a submenu knows
  how it was opened; every other caller passes a point.
- **The highlight under the pointer** appears when the fade ends.
- **Items that paint their own ground** (the list of who reacted, the key
  legend, a poll's menu) were not looked at; they would show an opaque
  block in the picture.
- **Other scales, a second display, the night theme**: not run.

## If it becomes a go

- Remove the option and let the fade follow `Ui::AdvancedMotion()`.
- Pass how the menu was opened to top menus, so keyboard users get it
  instantly.
- Look at the three kinds of item above.
