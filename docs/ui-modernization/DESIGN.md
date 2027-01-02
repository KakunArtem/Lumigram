# Design values

The sizes and corners Soft Panels uses, at 100% interface scale. The style
files are the source; this list follows them. Colors and fills are in the
[architecture](architecture.md#material-fills-c3).

For new work, pick a step from this list. If none fits, add the new number here
with its reason. Change a value in its style file and here together, then run
the [check](#checking-this-list).

File paths are relative to `Telegram/`.

## Radius

The steps are 8, 10, 12, 14 and 18 px, and a full pill. The user chose on
2026-12-23 to keep this scale and to move the last 9 px corners to 10.

| Value | Style name | File | Used for |
| --- | --- | --- | --- |
| `8px` | `boxRadius` | `lib_ui/ui/layers/layers.style` | Boxes; the same with Soft Panels off |
| `8px` | `menuSoftItemRadius` | `lib_ui/ui/widgets/widgets.style` | The highlight of a menu item |
| `8px` | `mainMenuSoftPanelsRowRadius` | `SourceFiles/window/window.style` | Main menu rows |
| `8px` | `peerListSoftPillRadius` | `SourceFiles/boxes/boxes.style` | Rows of the forward list |
| `8px` | `softPanelsAutocompleteRowRadius` | `SourceFiles/chat_helpers/chat_helpers.style` | Rows of the mention, hashtag and command lists |
| `10px` | `softPanelsBarRadius` | `SourceFiles/window/window_soft_panels.style` | Bars above a conversation and in the chat list |
| `10px` | `softPanelsButtonRadius` | `SourceFiles/window/window_soft_panels.style` | Buttons |
| `10px` | `dialogsSoftPanelsSearchRadius` | `SourceFiles/dialogs/dialogs.style` | Search field of the chat list |
| `10px` | `dialogsSoftPanelsRowRadius` | `SourceFiles/dialogs/dialogs.style` | Chat rows |
| `10px` | `windowFiltersSoftPanelsRadius` | `SourceFiles/window/window.style` | Folder pills in the rail |
| `10px` | `themeEditorSoftSampleRadius` | `SourceFiles/window/window.style` | Color samples in the theme editor |
| `12px` | `softPanelsPopupRadius` | `SourceFiles/chat_helpers/chat_helpers.style` | Popups, settings and menu cards, sign-in and lock cards, notifications, separate panels |
| `12px` | `popupMenuSoftRadius` | `lib_ui/ui/widgets/widgets.style` | Menus |
| `12px` | `themeEditorSoftRowRadius` | `SourceFiles/window/window.style` | Rows of the theme editor |
| `14px` | `bubbleRadiusSoftPanels` | `SourceFiles/ui/chat/chat.style` | Message bubbles |
| `14px` | `mainMenuSoftPanelsRadius` | `SourceFiles/window/window_main_menu.style` | Main menu, all four corners |
| `18px` | `softPanelsRadius` | `SourceFiles/window/window_soft_panels.style` | Navigation, conversation and third-column panels, the same as the composer |
| `18px` | `softPanelsComposeRadius` | `SourceFiles/chat_helpers/chat_helpers.style` | Composer, and the small bar with one button below a chat |
| `18px` | `themeEditorSoftSearchRadius` | `SourceFiles/window/window.style` | Search field of the theme editor |
| `18px` | `shareSoftSearchRadius` | `SourceFiles/boxes/share_box.style` | Search field of the share and forward boxes |

- **Buttons:** `softPanelsButtonRadius` is never more than half a button's
  height. A style's own `radius` of 6 or 8 px is raised to it; a smaller one or
  a full pill stays. A button at the bottom of a box is at most 36 px high
  (`softPanelsBoxButtonHeight`). The 32 px
  capsule of the conversation action uses it too, and so do the 28 px buttons
  over a conversation while messages are selected.
- **Share box comment:** `shareSoftComment` has 18 px as its `borderRadius`,
  like the search field above it.
- **Search field of the chat list:** `dialogsFilterSoftPanels` repeats the
  10 px as its `borderRadius`. The field draws nothing itself; keep the two
  equal.
- **Full pill:** `themeEditorSoftSave`, 20 px at 40 px high.
- **Drawings, not steps:** the rail's marker (2 px) and the monitor in the
  notification settings (6 px).

**Nested corners.** A shape 4 px inside another takes the outer radius less 4:
a 12 px menu holds 8 px items, and so does an autocomplete list. Elsewhere
use the step for that kind of element, as chat rows do: 10 px, 2 px from the
sides of the 18 px navigation panel.

Telegram's own 9 px corners, such as toasts, tooltips and the media viewer,
are the same with Soft Panels off and are not part of this scale.

## Border

| Value | Style name | File | Used for |
| --- | --- | --- | --- |
| `1px` | `softPanelsBorderWidth` | `SourceFiles/window/window_soft_panels.style` | The outline of panels, bars, the search field, the composer and popups: the border color of the [surface role](architecture.md#surface-roles-c4), or `shadowFg` with transparency off. The focused search field's outline is `activeLineFg` |

## Panel frame

| Value | Style name | File | Used for |
| --- | --- | --- | --- |
| `10px` | `softPanelsGap` | `SourceFiles/window/window_soft_panels.style` | Gap between panels |
| `margins(10px, 10px, 10px, 10px)` | `softPanelsFrame` | `SourceFiles/window/window_soft_panels.style` | Between the panels and the window edge; at the top, between the panels and the title bar |
| `margins(10px, 10px, 10px, 10px)` | `mainMenuFloatMargins` | `SourceFiles/window/window_main_menu.style` | Between the open main menu and the edges of the window body, the title bar included |
| `56px` | `softPanelsTopBarHeight` | `SourceFiles/window/window_soft_panels.style` | Headers and the search row |
| `64px` | `windowFiltersSoftPanelsWidth` | `SourceFiles/window/window.style` | Rail |

## Insets

Margins are left, top, right, bottom.

| Value | Style name | File | Used for |
| --- | --- | --- | --- |
| `margins(12px, 0px, 12px, 4px)` | `softPanelsBarMargins` | `SourceFiles/window/window_soft_panels.style` | A bar in its row |
| `margins(16px, 0px, 16px, 14px)` | `softPanelsComposeMargins` | `SourceFiles/chat_helpers/chat_helpers.style` | Composer in the conversation |
| `10px` | `topBarSoftInfoLeft` | `SourceFiles/info/info.style` | The chat's 38 px picture in a header, less the 2 px inside its button |
| `12px` | `settingsCardInset` | `SourceFiles/info/info.style` | Cards in settings, from each side |
| `margins(24px, 22px, 24px, 20px)` | `introSoftPanelsCard` | `SourceFiles/intro/intro.style` | Content in the sign-in card |
| `margins(24px, 22px, 24px, 20px)` | `lockSoftPanelsCard` | `SourceFiles/window/window_lock_widgets.style` | Content in the lock card |
| `4px` | `menuSoftItemMargin` | `lib_ui/ui/widgets/widgets.style` | Item highlight in a menu |

## Rows

| Value | Style name | File | Used for |
| --- | --- | --- | --- |
| `62px` | `dialogsRowHeight` | `SourceFiles/dialogs/dialogs.style` | Chat row; Telegram's own |
| `margins(6px, 1px, 2px, 1px)` | `dialogsSoftPanelsRowMargins` | `SourceFiles/dialogs/dialogs.style` | Highlight in a chat row |
| `margins(4px, 1px, 4px, 1px)` | `dialogsSoftPanelsNarrowRowMargins` | `SourceFiles/dialogs/dialogs.style` | The same in the narrow list |
| `margins(6px, 2px, 6px, 2px)` | `windowFiltersSoftPanelsPill` | `SourceFiles/window/window.style` | Pill in a rail button |
| `margins(12px, 0px, 12px, 0px)` | `mainMenuSoftPanelsRowMargins` | `SourceFiles/window/window.style` | Highlight in a main menu row |
| `margins(11px, 8px, 11px, 8px)` | `msgPadding` | `SourceFiles/ui/chat/chat.style` | Text in a bubble; Telegram's own |

## Elevation

A surface takes one level. Built by the
[depth and edges plan](plans/2026-12-23-polish-depth-edges.md) from the
[V1 reference](polish-references/v1-depth-edges/README.md).

| Level | Surfaces | Edge | Shadow |
| --- | --- | --- | --- |
| E0 Panel | Navigation, conversation and third-column panels | Border | The same as E2, in the gaps only, never on another panel |
| E1 Resting | Bars inside a panel | Border | None |
| E2 Floating | Message field, floating date, jump buttons, the open main menu | Border where there is one | `softPanelsShadowContact` and `softPanelsShadowWide`, with their `Night` pairs |
| E3 Popup | Emoji panel, autocomplete, folder icon panel, notification card; menus | Border | As upstream, or drawn by Windows |
| E4 Layer | Boxes over the dimmed window | Unchanged | Unchanged |

- **Shadow.** Two black layers from `Ui::Material::PaintFloatingShadow`:
  contact, blur 2 px, offset 0, 1; wide, blur 16 px, offset 0, 6. Opacity is
  0.06 and 0.10 by day, 0.30 and 0.32 at night.
- **No light top edge.** The border is the same on all four sides, day and
  night. A 1 px white line along the top was built first, at 0.80 by day and
  0.20 at night; the user found it too noticeable and had both removed.

## Brand color

The app's own colors, a gradient from cyan `#3EE6D6` to violet `#A96AF0`, are
constants in `Ui::Brand` (`SourceFiles/ui/ui_brand.cpp`), not theme colors.
They appear on the sign-in start screen and in the About box, nowhere else:
everyday controls keep the theme's accent. Text on the gradient is `#0F1C26`,
at least 4.95:1. With no chat open the letter takes the theme's color at 0.22.

| Value | Style name | File | Used for |
| --- | --- | --- | --- |
| `96px` | `introBrandMark` | `SourceFiles/intro/intro.style` | The icon on the start screen |
| `72px` | `aboutBrandMark` | `SourceFiles/boxes/boxes.style` | The icon in the About box |
| `18px` | `softPanelsEmptyLetterSkip` | `SourceFiles/chat_helpers/chat_helpers.style` | Between the letter and its label |
| `margins(16px, 6px, 16px, 7px)` | `softPanelsEmptyLabelPadding` | `SourceFiles/window/window_soft_panels.style` | Around that label on the see-through panel |

## Motion

How things move. Built by the [motion plan](plans/2026-12-23-polish-motion.md)
the [switch plan](plans/2026-12-24-animation-switch.md), the
[pacing plan](plans/2026-12-24-animation-pacing.md), the
[small movement plan](plans/2026-12-24-animation-small.md) and the
[larger transitions plan](plans/2026-12-24-animation-larger.md); the
[animation plan](animation-plan.md) adds the rest.

There are three levels, and one question decides between the last two:

| Level | When | What moves |
| --- | --- | --- |
| Off | "Interface animations" is unchecked, or a battery saving mode is on | Nothing |
| Standard | Animations are on and `Ui::AdvancedMotion()` is false | What moved before the animation plan |
| Advanced | `Ui::AdvancedMotion()` is true: the "Advanced animations" switch is on, the Soft Panels layout is on, animations are on and Windows' "Animation effects" are on | Standard plus the animation plan's new movement |

New movement asks `Ui::AdvancedMotion()` (`lib_ui/ui/effects/soft_motion.h`)
and nothing else. When the answer is false it shows its end state at once.

Durations are constants in code, not style values, so the
[check](#checking-this-list) does not cover this table.

| Value | Constant | File | Used for |
| --- | --- | --- | --- |
| 180 ms, `anim::easeOutCubic` | `kGlideDuration` | `SourceFiles/ui/ui_selection_glide.cpp` | The highlight of the open chat and folder gliding to the next one |
| 20 ms | `kMaxStep` | the same file | The most one late frame counts for in a glide, except during fast clicking and in a glide started on press |
| 500 ms | `kQuickGap` | the same file | Fast clicking: the highlight moved less than this long ago. Its next move is quicker and late frames count in full, so it keeps up |
| 70 ms, `anim::easeOutCubic` | `kQuickGlideDuration` | the same file | The glide during fast clicking |
| 84 radians a second, critically damped | `Ui::kQuickSpringResponse` | `SourceFiles/ui/ui_selection_glide.h` | The highlight's spring during fast clicking, with Advanced on: three times the usual one |
| 120 ms, `anim::easeOutCubic` | `kPressGlideDuration` | `SourceFiles/ui/ui_selection_glide.cpp` | The chat list's highlight gliding to a chat from the moment the mouse button goes down on it |
| 250 ms | `kPressGlideClickTime` | `SourceFiles/dialogs/dialogs_inner_widget.cpp` | After a press that started that glide, how long a drag of the chat cannot begin, so a fast click that slides off its chat still opens it |
| 40 radians a second, critically damped | `Ui::kPressSpringResponse` | `SourceFiles/ui/ui_selection_glide.h` | The same glide's spring, with Advanced on |
| 150 ms, `anim::easeOutCubic` | `slideWrapDuration` in `lib_ui/ui/basic.style` | `lib_ui/ui/wrap/slide_wrap.cpp` | Bars and sections that slide open or closed; the curve is linear with the layout off |
| The same spring, 0.5 px, 1000 ms at most | `kSpringPrecision`, `kSpringMaxDuration` | the same file | The highlight with Advanced on: a second click turns it without losing its speed |
| 0.97, 120 ms, `anim::easeOutCubic` | `kPressScale`, `kPressDuration` | `lib_ui/ui/widgets/buttons.cpp` | A pill button (`FlatButton` with a capsule) while held. Advanced only |
| 0.8, 150 ms, `anim::easeOutCubic` | `kBadgeScale`, `kBadgeDuration` | `SourceFiles/ui/controls/jump_down_button.cpp` | The jump button's counter appearing. Advanced only |
| 150 ms, `anim::easeOutCubic` | `kHeaderSlideDuration` | `SourceFiles/history/view/controls/history_view_compose_controls.cpp` | The strip above the message field opening and closing. Advanced only |
| 0.96 | `kSoftShowScale` | `lib_ui/ui/layers/layer_widget.cpp` | A box's size while it fades in or out; it follows the fade. Advanced only |
| 200 ms, `anim::easeOutCubic` | `kMoveDuration` | `SourceFiles/dialogs/dialogs_moved_row_slide.cpp` | A chat sliding to its new place in the list, and the chats between making room. Advanced only |
| 200 ms, `anim::easeOutCubic`; the old screen gone at half of it | `kShortMoveDuration` | `SourceFiles/window/window_slide_animation.cpp` | Going forward to a screen or back by a short move and a fade. Advanced and a translucent chat surface only; otherwise the slide |
| `24px` | `slideShortShift` | `SourceFiles/window/window_soft_panels.style` | How far the new screen moves in that change |
| 28 radians a second, critically damped | `Ui::kSpringResponse` | `lib_ui/ui/effects/soft_motion.h` | `Ui::Spring`: movement that can be given a new target on the way. It never passes its target |
| 20 ms | `kSpringMaxStep` | `lib_ui/ui/effects/soft_motion.cpp` | The most one late frame counts for in a spring |
| 1000 ms | `kSpringMaxDuration` | the same file | A spring lands on its target after this long at the latest |
| 0.5 | `Ui::Spring`'s `precision` | `lib_ui/ui/effects/soft_motion.h` | How close, in the spring's own unit (a pixel), counts as arrived |
| `anim::easeOutCubic` in place of `anim::linear` | none | `lib_ui/ui/widgets/discrete_sliders.cpp`, `SourceFiles/history/view/history_view_corner_buttons.cpp` | The line under a tab; the jump-to-bottom button and its neighbours. Layout on only |
| `anim::easeOutCubic` in place of `anim::sineInOut` | none | `SourceFiles/history/view/history_view_list_widget.cpp`, `SourceFiles/history/history_widget.cpp` | A jump to a message or to the bottom of a chat. Layout on only |
| 160 ms | `kSoftHideDuration` | `lib_ui/ui/toast/toast.cpp` | A toast leaving, in place of one second. Layout on only |
| 130 ms | `kSoftHideDuration` | `lib_ui/ui/layers/layer_widget.cpp` | A dialog closing, in place of 200 ms, when it gave no duration and the main menu is not shown. Layout on only |

A toast in the middle of the window rises and sinks by this much:

| Value | Name | File |
| --- | --- | --- |
| `8px` | `softPanelsToastRise` | `SourceFiles/window/window_soft_panels.style` |

## Checking this list

It compares the values, not the last column. From the repository root, it prints each row that no longer matches its style
file, then `45 rows checked`:

```powershell
$n = 0; Get-Content docs\ui-modernization\DESIGN.md | ForEach-Object { if ($_ -match '^\| `([^`]+)` \| `(\w+)` \| `([^`]+\.style)` \|') { $n++; $line = $Matches[2] + ': ' + $Matches[1] + ';'; if (!(Select-String -Path "Telegram\$($Matches[3])" -SimpleMatch $line -Quiet)) { "MISMATCH $line" } } }; "$n rows checked"
```
