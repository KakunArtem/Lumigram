# Soft Panels redesign architecture

Date: 2026-10-29, updated 2026-10-30. Status: proposal for review. This
document expands the [implementation roadmap](implementation-plan.md) into the
complete list of components to build, the contracts between them and one plan
per component. It is also the main record of the redesign's
[progress](#progress) and [open decisions](#open-decisions). It changes no
confirmed user decision; proposals and assumptions are labeled.

Inputs: the [project brief](README.md), the
[readable Soft Panels exploration](explorations/README.md) (the appearance
target), the [approved reference](reference/README.md), the
[element map](element-map.md), the [design directions](design-directions.md)
and the [native backdrop prototype plan](plans/2026-10-28-native-backdrop-prototype.md).

## Progress

Snapshot 2026-11-28: C1 to C19 each have a plan and a visual reference, and
every build task is committed. What stays open is mostly the check tasks, as
each row says. Work done after the plans is listed under
[After the plans](#after-the-plans). Rows are in execution order.

Update a row whenever a plan task commits: the tasks done, the status and the
record the plan writes (paths are under `docs/ui-modernization/`). Statuses
are Grouped (elements listed, no plan yet), Not started, In progress, Blocked
(say on what) and Done (every task committed and the plan's "Done when" list
holds). A plan corrected before
execution keeps its row; note the correction in the plan.

| ID | Component | Plan | Visual reference | Tasks done | Status | Record |
| --- | --- | --- | --- | --- | --- | --- |
| C1 | Native backdrop | [plan](plans/2026-10-28-native-backdrop-prototype.md) | [reference](component-references/c1-native-backdrop/README.md) | 7 / 7 | Done: user chose Acrylic on 2026-11-06 and waived the manual rows and Task 2's Settings check; native backdrop response measured | `decisions/2026-10-native-backdrop.md` |
| C16 | Verification tooling | [plan](plans/2026-10-29-verification-tooling.md) | [reference](component-references/c16-verification-tooling/README.md) | 2 / 4 | In progress: all tools implemented; native fixture suite passed, Telegram and 150% monitor acceptance pending | `tools/`, `checks/README.md` |
| C2 | Material state | [plan](plans/2026-10-29-material-state.md) | [reference](component-references/c2-material-state/README.md) | 3 / 4 | In progress: service and native-frame fallback tested; the user turned transparency effects and high contrast off and on in a real window on 2026-11-13 and the app followed live (seen, not measured); a separate chat window was seen frosted on 2026-11-21; screen-level solid parity pending | `checks/material-state.md` |
| C3 | Material fills | [plan](plans/2026-10-29-material-fills.md) | [reference](component-references/c3-material-fills/README.md) | 3 / 3 | Done: 49 unit, 142 service and 79 regression checks passed; floors re-measured on native Acrylic 2026-11-06; native visual acceptance tracked separately | `checks/material-fills.md` |
| C4 | Surface roles | [plan](plans/2026-10-29-surface-roles.md) | [reference](component-references/c4-surface-roles/README.md) | 5 / 5 | In progress: all tasks committed; 63 unit and 66 native fixture checks pass; the plan's visible desktop checks are pending | `checks/surface-roles.md`, `checks/opaque-paint-audit.md` |
| C5 | Transparent grabs | [plan](plans/2026-10-29-transparent-grabs.md) | [reference](component-references/c5-transparent-grabs/README.md) | 4 / 4 | In progress: all tasks committed; search animation loading-order bug fixed and verified; visible-desktop acceptance pending | [search animation fix](checks/transparent-grabs.md#resolved-blocker-before-c7-static-search-animation), `checks/grab-audit.md` |
| C6 | Toolkit fork | [plan](plans/2026-10-29-toolkit-fork.md) | [reference](component-references/c6-toolkit-fork/README.md) | 3 / 3 | Done: both published branches matched unchanged pins at the time; checkout sync and anonymous toolkit clone checks pass. Since 2026-11-28 `lib_base` follows upstream by the user's choice; only `lib_ui` is forked | [fork verification](toolkit-fork.md#c6-verification) |
| C7 | Shell layout | [plan](plans/2026-10-29-shell-layout.md) | [reference](component-references/c7-shell-layout/README.md) | 4 / 4 | In progress: all tasks committed; 117 unit and 708 native checks passed; native matrix recorded, desktop acceptance pending | [shell checks](checks/shell-layout.md) |
| C8 | Title bar | [plan](plans/2026-10-29-title-bar.md) | [reference](component-references/c8-title-bar/README.md) | 2 / 3 | In progress: Tasks 1 and 2 committed, toolkit fork and app published; implementation verified with 1024 native and 136 regression checks; native caption hidden under the translucent title; snap flyout, system menu, minimize and Win+Up seen on the desktop, and maximize, left snap and restore on 2026-11-21; Task 3's remaining rows pending | [title checks](checks/title-bar.md) |
| C17 | Shared controls | [plan](plans/2026-10-30-shared-controls.md) | [reference](component-references/c17-shared-controls/README.md) | 3 / 4 | In progress: fill mapping, lists and raised colors built and published with the `lib_ui` pointer; 308 native and 142 unit checks pass, and the audit is recorded; two resting boxes seen in signed-in screenshots, other states pending | [shared controls checks](checks/shared-controls.md) |
| C18 | Foundations | [plan](plans/2026-10-31-foundations.md) | [reference](component-references/c18-foundations/README.md) | 2 / 3 | In progress: icon colors built; the system font default was tried and withdrawn at the user's choice, so Default stays Open Sans; automated checks pass and a code search found no new motion; icons not yet checked in a real window | [foundations checks](checks/foundations.md) |
| C9 | Navigation rail | [plan](plans/2026-10-29-navigation-rail.md) | [reference](component-references/c9-navigation-rail/README.md) | 3 / 4 | In progress: light rail, pills, marker and rounded drawer built; native checks pass and the user checked the open drawer; the rail has not been seen in a real window | [navigation rail checks](checks/navigation-rail.md) |
| C10 | Chat list and search | [plan](plans/2026-10-29-chat-list.md) | [reference](component-references/c10-chat-list/README.md) | 3 / 4 | In progress: row pills, search pill, raised hover text and the stories ring built; native checks pass and the user approved the look in a real window; individual states are not confirmed | [chat list checks](checks/chat-list.md) |
| C11 | Conversation chrome | [plan](plans/2026-10-29-conversation-chrome.md) | [reference](component-references/c11-conversation-chrome/README.md) | 3 / 4 | In progress: header, bars and chat background built; automated checks pass, the user confirmed the chat background in a signed-in chat and shared one signed-in screenshot of the header and pinned pill; other modes, other bars and animations still need a signed-in check | [conversation checks](checks/conversation-chrome.md) |
| C12 | Composer | [plan](plans/2026-10-29-composer.md) | [reference](component-references/c12-composer/README.md) | 3 / 4 | In progress: both composers and recording built; style and painting checks pass, and the user shared one signed-in screenshot of the empty composer; other states still need a signed-in check | [composer checks](checks/composer.md) |
| C13 | Messages | [plan](plans/2026-10-29-messages.md) | [reference](component-references/c13-messages/README.md) | 1 / 3 | In progress: bubble radius, service and unread colors and scroll colors built; 256 native checks pass; the message survey needs a signed-in window | [conversation checks](checks/conversation-chrome.md), [messages checks](checks/messages.md) |
| C14 | Transient surfaces | [plan](plans/2026-10-29-transient-surfaces.md) | [reference](component-references/c14-transient-surfaces/README.md) | 4 / 5 | In progress: the user approved the look in a real window on 2026-11-08; Tasks 1–4 committed; popup Acrylic is a go at an 80 % fill by the user's choice, and its backdrop is not measurably see-through at that fill; 228 native checks pass; panels stay opaque, and boxes and inline results keep their radius; Task 5 checks pending | [transient surfaces checks](checks/transient-surfaces.md), [popup Acrylic record](decisions/popup-acrylic.md) |
| C19 | Separate windows | [plan](plans/2026-10-31-separate-windows.md) | [reference](component-references/c19-separate-windows/README.md) | 3 / 4 | In progress: Task 2 (rounded notifications) committed, moved ahead of the rest of C14 by the user; the user approved the cards in a real window on 2026-11-08; scale and second-monitor checks not run, and RTL does not apply (see `checks/final.md`). Task 1 (restore shell material) committed and built; the shell shares the main window's title and backdrop setup; on a restart with a saved separate window on 2026-11-21 the restored window filled its first frame 30 ms after the click, so the shell itself was never seen. Task 3 (12 px separate panels) committed; the location picker filled down to the bottom corners, so the user chose on 2026-11-12 to inset panel content by the radius when there is no bottom bar; the user approved it in a real window; payments and Passport not checked. Task 4 partial: the code audit is in `checks/separate-windows.md`; the screenshot rows are not run, and C3's process-wide secondary text reaches the media viewer, calls and Instant View, which the user chose to keep on 2026-11-12 | `checks/separate-windows.md` |
| C15 | Info, settings and specialized screens | [plan](plans/2026-10-29-info-settings.md) | [reference](component-references/c15-info-settings/README.md) | 4 / 4 | Blocked on a test account: every task is committed, but the plan's "Done when" needs the sign-in screens to pass, and the code, password and sign-up steps need an account (status corrected 2026-11-28). Task 4's final record is `checks/final.md`; the user ran keyboard focus, transparency off, high contrast and 200% scale on 2026-11-13, and the matrix rows not run are listed there. Task 3 (defaults) committed with the user's decisions of 2026-11-13: transparency and the frosted chat area on by default; "Use Soft Panels layout" and "Use transparency in menus" are KV prefs (`soft_panels_layout`, `popup_material`), on by default, migrated once from the old options, which stay registered but unlisted. Throwaway profiles showed stored on, stored off and unset migrate to on, off and on; the user's profile migrated on/on and did not migrate again after a restart. A profile with no signed-in account clears all prefs on every start (`resetOnLastLogout`), so there the old options apply each time. Task 2 (lock and sign-in) committed: Window role behind, a 12 px Popup-role card around the content, drawn by `Window::SoftPanels::PaintCard`; the card also covers the start step, and on sign-in its bottom follows the step's lowest visible control. The user approved the lock screen; the start, QR and phone steps were captured in a throwaway profile; the code, password and sign-up steps need an account and were not run. Task 1 (info and settings) committed; the user approved the third-column profile on 2026-11-12. Layers (Settings, a profile in a layer) take the near-opaque Popup role, so they look unchanged. The info top bar is 56 px under Soft Panels; its controls move by a `controlsTop` style field that is 0 upstream. No top-level settings row has its own fill; the only ones are in group calls, live streams and the wallet (C19). `BalancePill::grabEmpty` keeps `GrabWidget`: the profile cover behind it is opaque in both modes, and the wallet flight needs it to hide the pill. The profile tabs slide paints the Conversation role even inside a layer | `checks/final.md` |

## Open decisions

The plans are written against the assumption in the second column. Each
decision is the user's; "Needed before" is the last point where an answer
changes no written code. Record answers in the [project brief](README.md) as
user decisions with the date, then remove the row here.

None is open. The last one, the composer's drop shadow, was answered on
2026-12-23: two layers, built by the
[depth and edges plan](plans/2026-12-23-polish-depth-edges.md).

The [visual polish plan](polish-plan.md) keeps its own tracking table and its
own list of open decisions for the work that follows C1 to C19. So does the
[animation plan](animation-plan.md), which follows the polish plan.

## After the plans

These presentation changes landed after the [final record](checks/final.md)
(d3fad5206d) with no plan of their own, and no check record covers them. Icon
and rename work is left out.

| Change | Commits | Main code |
| --- | --- | --- |
| Settings sections group rows into rounded cards; rows hover as an inset pill and sit centred in their card | c78a4824ed, cb167ea641 | `Window::SoftPanels::SetupCards`, `Ui::kCardTitleProperty`, `Ui::kCardsProperty`, `Ui::CardRowShape` |
| Main menu items in rounded cards | 237dc9202d | `Window::SoftPanels::SetupCards` |
| Share and forward boxes restyled; the forward box paints its background when the list fill is transparent | f667f472dd, 0c28a4a4b0, a451ee686a | `PeerListBox::setSoftStyle`, `PeerListContent::setSoftCard` |
| New-login prompt drawn as a soft card | 4be0ecde0c | `Ui::Material::PaintListCard` |
| Scroll thumbs grow on hover under Soft Panels | afbf7a0a4c (`lib_ui` pin) | `lib_ui` scroll areas |
| Theme editor panel restyled | 0fe357cceb | `window/themes/window_theme_editor*` |
| Window transparency slider | 513c3d0377 | [Material fills](#material-fills-c3), [settings](#settings-and-switches) |

## Confirmed direction

Recorded by the user and repeated here only so that the component contracts
can refer to it:

- Soft Panels with thin borders, translucent contacts and conversation panels,
  and readable message content and inputs.
- The readable exploration is the appearance target. Acrylic is the working
  guideline for the native material; Mica stays the alternative.
- Telegram behavior is preserved; only presentation changes.

## Assumptions used by every plan

These began as the roadmap's proposals; the source column says which the
user has since decided. Each plan depends on them; if one changes, the plans
named in the last column change.

| Assumption | Source | Plans affected |
| --- | --- | --- |
| Material requires Windows 11 build 22621 or later. | User decision 2026-10-31 | Material state |
| `lib_ui` is forked as `KakunArtem/lib_ui`, branch `soft-panels`, before Phase 3; `lib_base` follows upstream. | User decision 2026-10-31; `lib_base` changed 2026-11-28 | Toolkit fork, Title bar, Transient surfaces |
| "Window transparency" is on by default, and in material mode the chat area shows the frosted material instead of the wallpaper. Until C15 both were off. | User decision 2026-11-13 (C15), replacing roadmap decision 3 | Material state, Conversation chrome |
| The Soft Panels layout and element styles are compiled for every platform, but the layout switch and material exist only on Windows. | User decision 2026-10-30: Windows first | Shell layout and every element plan |
| Material is refused while the native window frame is on. | User decision 2026-10-31 | Material state, Title bar |
| The Phase 1 prototype ends in go or conditional go with Acrylic. | Phase 1 plan | Every plan after Phase 1 |

A no-go in Phase 1 does not cancel the layout and element plans: they work in
solid mode. It replaces the Native backdrop component and adjusts the
Material state plan; see [What a Phase 1 no-go changes](#what-a-phase-1-no-go-changes).

## Layer model

The redesign is five layers. Upper layers depend only on the interfaces of
lower layers, never on Windows APIs.

```text
  Element styling     rail, chat list, header and bars, composer, messages,
                      transient surfaces, info and settings
        |  uses roles, fills, tokens
  Shell layout        Soft Panels frame, panel containers, title area
        |  uses roles, fills
  Surface roles       one paint helper per fill site, opaque-paint audit,
                      transparent grabs
        |  uses state, fills
  Material state      policy, setting, live state producer, fill calculator
        |  uses backdrop result
  Native backdrop     DWM backdrop and frame extension (Windows only)
```

Two properties hold at every layer:

- **Solid parity.** With material inactive, every role paints exactly the
  opaque palette color it painted before, so the app looks like the Soft
  Panels layout without transparency. With the Soft Panels switch also off,
  the app looks like upstream Telegram.
- **Paint once.** A translucent fill is painted by exactly one widget per
  screen region. Children over it paint nothing there; otherwise alpha
  accumulates and the region turns opaque.

## Verified source facts

Facts from the roadmap stay valid. This survey (2026-10-29, macOS checkout
with uninitialized submodules) adds the following, all in `Telegram/SourceFiles/`.
`lib_ui` facts come from the roadmap's Windows survey and must be rechecked at
the pinned submodule commit before editing.

| Fact | Where | Consequence |
| --- | --- | --- |
| 53 `.cpp` files set `Qt::WA_OpaquePaintEvent`, among them the folder rail container, the chats list inner widget, the chat header, the info content widget and the main menu. | `grep -rln WA_OpaquePaintEvent` | Each widget over a translucent region must drop the attribute in material mode, or Qt skips painting what is behind it and leaves stale pixels. |
| The folder rail container `_outer` is opaque and fills itself with `st::windowFiltersButton.textBg`. | `FiltersMenu::FiltersMenu` in `window/window_filters_menu.cpp` | The rail is one paint site plus one opaque attribute. |
| The rail is created as a child of the window body by `SessionController::toggleFiltersMenu`. | `window/window_session_controller.cpp` | The navigation panel container must contain the rail and the chats list together. |
| `MainWidget::updateControlsGeometry` places the chats list, the side shadow, the main section and the third column with no gaps. | `mainwidget.cpp` | Panel insets and gaps are added in one function. |
| `Window::MainWindow::updatePalette` sets `QPalette::Window` to `st::windowBg`. | `window/main_window.cpp` | Material mode must keep that palette entry transparent. |
| `MainWindow::updateControlsGeometry` stacks the title shadow, outdated bar, screen reader bar, right column and body. | `window/main_window.cpp` | The outer frame inset belongs to the body geometry. |
| The chats list fills above, between and below its scroll area in `Dialogs::Widget::paintEvent`. | `dialogs/dialogs_widget.cpp` | Three fill rectangles become one role call. |
| `HistoryWidget::paintEvent` calls `SectionWidget::PaintBackground` and `HistoryWidget::drawField` fills `st::historyReplyBg`. | `history/history_widget.cpp` | The wallpaper and the older composer have separate paint sites. |
| `ComposeControls` fills `st::historyComposeAreaBg` in its paint request. | `history/view/controls/history_view_compose_controls.cpp` | The newer composer has its own paint site. |
| `TopBarWidget::paintEvent` fills `st::topBarBg` over `st::topBarHeight` (54 px in `info/info.style`). | `history/view/history_view_top_bar_widget.cpp` | Header fill is one site; its opaque attribute toggles during animation. |
| `Ui::EnsureBubblesReadable`, `Ui::IsDarkPalette` and `Ui::EnsurePeerNameReadable` already enforce readability floors. | `ui/chat/chat_theme_readability.h` | The fill calculator reuses the dark-palette test and follows the same floor idea. |
| Bubble radii come from `BubbleRadiusSmall()` / `BubbleRadiusLarge()` with an existing small-radius option. | `ui/chat/chat_style_radius.h`, `ui/chat/chat.style` | Bubble shape changes are style values, not new painting. |
| 33 `Ui::GrabWidget` call lines in `window/`, `history/`, `dialogs/` and `mainwidget.cpp`; 58 files use it app-wide. | `grep -rn GrabWidget` | The roadmap counted 27 sites; this count includes `mainwidget.cpp`. The grab plan audits by file instead of relying on a count. |
| `Core::Settings::writePref` / `readPref` store KV prefs; `Window::Theme::IsNightModeValue()` reports night mode. | `core/core_settings.h`, `window/themes/window_theme.h` | The setting needs no serialization change; night mode is observable. |
| Unit tests live in `tests/test_*.cpp` with CMake files under `Telegram/cmake/`; the `-testagent` harness in `test/` captures widget pixels. | `tests/`, `test/README.md` | Pure logic is unit-tested; widget captures cannot see DWM composition, so desktop checks stay in PowerShell. |
| `ui/chat/` bars, `ui/controls/send_button.cpp`, `window/window_slide_animation.cpp` and `ui/chat/chat_theme_readability.cpp` are built in the `td_ui` library; `dialogs/ui/dialogs_layout.cpp`, `history/` sections and `window/section_widget.cpp` in the `Telegram` target. | `Telegram/cmake/td_ui.cmake`, `Telegram/CMakeLists.txt` | Paint-time material state must live in `td_ui`; see [Two namespaces, two targets](#two-namespaces-two-targets). |
| `ComposeControls` already paints a rounded background when its style's `radius` is above zero (`ComposeControls::paintBackground`, used by `storiesComposeControls`). | `history/view/controls/history_view_compose_controls.cpp`, `media/view/media_view.style` | The floating composer is a style plus placement, not new painting. |
| `ChatStyle::applyAdjustedServiceBg` overrides the wallpaper-derived service color; `SessionController::setChatStyleTheme` applies the theme to the chat style. | `ui/chat/chat_style.cpp`, `window/window_session_controller.cpp` | Service colors on the material background follow an existing override path. |
| Default secondary text `#999999` on white is 2.85:1; the exploration's colors give 0.78 navigation fill at 4.5:1 (light). | Calculated with the WCAG formula used by `Ui::CountContrast` | Fills alone cannot make default themes translucent; C3 adjusts secondary text. |
| A translucent Direct3D window has `WS_EX_NOREDIRECTIONBITMAP` (Qt patch 0060), and `BeginPaint` gives it an empty rect, so Qt's expose for it syncs nothing. Updates made while the window was minimized then stay dirty with no update request, and the window shows a stale frame until a resize (diagnosed 2026-11-10). | `QWindowsWindow::handleWmPaint`, `QWidgetRepaintManager::markDirty` in Qt; `WindowHelper::filterNativeEvent` in the `lib_ui` fork | The fork posts an update request on `WM_PAINT` for such windows. The root fix takes the region from `GetUpdateRgn` in Qt's `handleWmPaint` and needs a Qt rebuild. |

## Components

Each component has one responsibility, one owner directory and one plan.
"Phase" refers to the roadmap. IDs are used in plans and commit discussions.

| ID | Component | Responsibility | Main files | Depends on | Phase | Plan |
| --- | --- | --- | --- | --- | --- | --- |
| C1 | Native backdrop | Apply and refresh the DWM backdrop; report success. | `platform/win/window_material_win.*` | — | 1 | [prototype](plans/2026-10-28-native-backdrop-prototype.md) |
| C2 | Material state | Policy, user setting, startup capability and live state producer; production backdrop lifecycle. | `window/window_material_policy.*`, `window/window_material.*` | C1 | 2 | [material state](plans/2026-10-29-material-state.md) |
| C3 | Material fills | Contrast-driven fill colors and derived border colors from the active palette. | `window/window_material_fills.*` | C2 | 2 | [material fills](plans/2026-10-29-material-fills.md) |
| C4 | Surface roles | Role painting helper, paint-site conversion, opaque-paint audit, window palette. | `ui/ui_material.*` (`td_ui`), existing paint sites | C2, C3 | 2 | [surface roles](plans/2026-10-29-surface-roles.md) |
| C5 | Transparent grabs | Section and slide animations without opaque flashes. | `Ui::GrabWidget` callers, `window/window_slide_animation.*` | C4 | 2 | [transparent grabs](plans/2026-10-29-transparent-grabs.md) |
| C6 | Toolkit fork | Forked `lib_ui` remote (`lib_base` follows upstream), submodule pointers and the rule for upstream merges. | `.gitmodules`, `Telegram/lib_ui` | — | before 3 | [toolkit fork](plans/2026-10-29-toolkit-fork.md) |
| C7 | Shell layout | Soft Panels switch, outer frame, gaps and rounded panel containers in one-, two- and three-column layouts. | `window/window_soft_panels.*`, `mainwidget.cpp`, `window/main_window.cpp` | C4, C5 | 3 | [shell layout](plans/2026-10-29-shell-layout.md) |
| C8 | Title bar | Transparent title area with the existing caption buttons, drag regions and inactive state. | forked `lib_ui/ui/platform/win/`, `platform/win/main_window_win.cpp` | C3, C6, C7 | 3 | [title bar](plans/2026-10-29-title-bar.md) |
| C9 | Navigation rail | Folder rail and main menu entry on the shared navigation panel. | `window/window_filters_menu.*`, `window/window.style`, `window/window_main_menu.*` | C4, C7 | 4 | [navigation rail](plans/2026-10-29-navigation-rail.md) |
| C10 | Chat list and search | Search field, rows, states, archive, topics and stories strip. | `dialogs/`, `dialogs/dialogs.style` | C4, C7 | 4 | [chat list](plans/2026-10-29-chat-list.md) |
| C11 | Conversation chrome | Header, pinned and contextual bars, "Window material" chat background. | `history/view/history_view_top_bar_widget.*`, `ui/chat/*_bar.*`, `ui/ui_material_bars.*`, `window/section_widget.cpp` | C4, C7 | 5 | [conversation chrome](plans/2026-10-29-conversation-chrome.md) |
| C12 | Composer | Floating rounded composer in both implementations with every state. | `history/view/controls/`, `history/history_widget.cpp`, `chat_helpers/chat_helpers.style` | C4, C7 | 6 | [composer](plans/2026-10-29-composer.md) |
| C13 | Messages | Bubbles, service messages, date pills, reactions and attachment cards. | `ui/chat/chat.style`, `history/view/`, `history/view/media/` | C3, C11 | 7 | [messages](plans/2026-10-29-messages.md) |
| C14 | Transient surfaces | Menus, tooltips, pickers, boxes and toasts; optional popup Acrylic. | forked `lib_ui/ui/widgets/`, `lib_ui/ui/layers/`, `chat_helpers/`, `boxes/` | C6, C9–C13, C17 | 8 | [transient surfaces](plans/2026-10-29-transient-surfaces.md) |
| C15 | Info, settings and specialized screens | Info pane, settings, lock and intro screens, final accessibility pass. | `info/`, `settings/`, `intro/`, `window/window_lock_widgets.*`, forked `lib_ui` settings rows | C14 and every earlier plan | 9 | [info and settings](plans/2026-10-29-info-settings.md) |
| C17 | Shared controls | Buttons, fields, settings rows, list rows and dividers on the role fills; readable state colors. | forked `lib_ui/ui/widgets/soft_controls.*`, `boxes/peer_list_box.cpp`, `ui/widgets/multi_select.cpp` | C3, C4, C6, C7 | 3, after C8 | [shared controls](plans/2026-10-30-shared-controls.md) |
| C18 | Foundations | Readable icon colors, the default font decision and motion checks. | C3's adjusted entries, `ui/ui_material.*` (font default), `core/application.cpp`, `ui/boxes/choose_font_box.cpp` | C3, C7, C17 | 3, after C17 | [foundations](plans/2026-10-31-foundations.md) |
| C19 | Separate windows | Restore shell material; the popup shape for notifications and separate panels; every other separate window checked unchanged. | `window/window_restore_shell.*`, `window/notifications_manager_default.*`, forked `lib_ui/ui/widgets/separate_panel.*` | C2, C4, C8, C14 | after 8 | [separate windows](plans/2026-10-31-separate-windows.md) |
| C16 | Verification tooling | Backdrop, contrast and screenshot checks reused by every phase. | `docs/ui-modernization/tools/`, `tests/` | C1 | 1–9 | [verification tooling](plans/2026-10-29-verification-tooling.md) |

Order: C1 → C2 → C3 → C4 → C5; C6 any time before C8; C7 → C8 → C17 → C18;
then C9–C12 in parallel, with C13 after C11; C14 Tasks 1–3; C19 Task 2
(notifications, moved forward by the user on 2026-11-08); the rest of C14;
the rest of C19; C15. C16 grows alongside: its contrast tool is needed by C3
and its screenshot matrix by C7.

## Coverage of the element map

Every family of the [element map](element-map.md) has an owner, and every
owner has a plan.

| Element family | Owner | Notes |
| --- | --- | --- |
| Visual foundations | C2, C3, C4, C7, C18 | Roles, tint, radii and borders; C18 raises grey icon colors, holds the font decision and checks motion. Sizes, icon shapes and durations keep Telegram's values. |
| Window shell | C7, C8 | Frame, gaps, panels, title area and caption buttons. |
| Shared controls | C17 | One mapping for surface fills and hover in buttons, fields, settings rows, list rows and dividers. Earlier plans restyle single instances: the search field (C10), the composer field (C12) and the history scroll colors (C13). |
| Navigation and accounts | C9 | The account switcher lives in the main menu; the narrow chats list is C10. |
| Chat list and search | C10 | The folder tabs strip, shown when folders are tabs instead of the rail, paints no fill; C17 checks it. |
| Conversation header and bars | C11 | |
| Messages and conversation canvas | C11, C13 | C11 owns the chat background option, C13 the colors over it. |
| Message attachments | C13 | Verified, not restyled; GPU children keep opaque fills. |
| Composer | C12 | Autocomplete above the composer is C14. |
| Transient surfaces | C14 | |
| Info and settings | C15 | |
| Secondary and specialized screens | C15, C19 | C15 owns lock and sign-in; C19 owns the separate windows (media viewer, stories, calls, Mini Apps, Instant View, notifications, restore shell) and keeps them opaque. The audio player and call bars sit in the conversation panel (C7). |

## Shared contracts

Plans refer to these names. A plan that needs a different shape amends this
section in the same change.

### Two namespaces, two targets

Most widgets to restyle live in the `Telegram` target, but `ui/chat/` bars,
`ui/controls/`, `dialogs/ui/dialogs_stories_list.cpp`,
`window/window_slide_animation.cpp`, `ui/chat/chat_theme_readability.cpp` and
`ui/color_contrast.cpp` are built in the separate `td_ui` library
(`Telegram/cmake/td_ui.cmake`), which cannot call into the `Telegram` target.
The material code is therefore split:

- `Window::Material` (`window/window_material*`, `Telegram` target) decides:
  policy, setting, capability, live refresh, fill calculation and palette
  adjustment. It is the only writer of paint-time state.
- `Ui::Material` (`ui/ui_material.{h,cpp}`, `td_ui` target) holds paint-time
  state and every painting helper, readable from both targets.

### Material state (C2)

`Window::Material` in `window/window_material.h`:

| Name | Meaning |
| --- | --- |
| `bool Capable()` | Fixed at startup: the main window was created translucent and the backdrop call succeeded. |
| `bool Active()` / `rpl::producer<bool> ActiveValue()` | `Capable()` and the live environment still allows material (transparency effects on, high contrast off, native frame off). Changes at runtime without restart. |
| `void Refresh()` | Re-read the environment after `WM_SETTINGCHANGE` and update `ActiveValue()`. |

Every `ActiveValue()` change is forwarded to `Ui::Material::SetActive`.
The service also observes `nativeWindowFrameChanges()`: the existing checkbox
applies live, so enabling the frame immediately switches material to solid.

### Paint-time state (C4)

`Ui::Material` in `ui/ui_material.h` (`td_ui`):

| Name | Meaning |
| --- | --- |
| `enum class Surface` | The roles listed under Material fills. |
| `bool Active()` / `rpl::producer<bool> ActiveValue()` | Mirror of `Window::Material::ActiveValue()`; `false` until set. |
| `QColor Fill(Surface)` / `QColor Border(Surface)` / `rpl::producer<> FillsChanged()` | Cached fills published by C3. |
| `bool SoftPanels()` / `rpl::producer<bool> SoftPanelsValue()` | The Soft Panels layout switch (C7), fixed at startup because the switch needs a restart; `false` on platforms other than Windows. |
| `void SetActive(bool)`, `void SetFills(...)`, `void SetSoftPanels(bool)` | Writers, called only from the `Telegram` target. |
| `void ReplaceFill(Surface, const QColor&)` | Changes one fill and repaints the widgets bound by `RepaintOnFillsChanged`, without `FillsChanged()` or a new `Revision()`, so running slides go on. Used by V5 when another chat opens. |
| `rpl::producer<> FillReplaced()` | Fires after `ReplaceFill`, for colors computed from a fill. |

The policy (`window/window_material_policy.h`, from Phase 1) keeps its pure
`Decide(const Environment&)`. C2 replaces the prototype option with the user
setting and adds the runtime fields used by `Active()`.

The setting is the KV pref `window_material` read through
`Core::Settings::readPref<bool>`; it requires a restart because the window's
translucency is fixed before its native handle exists.

### Material fills (C3)

`Surface` is declared in `ui/ui_material.h`; the pure calculator is
`Window::Material` in `window/window_material_fills.h`:

```cpp
enum class Surface { // Ui::Material::Surface
	Window,       // outer frame and gaps
	Navigation,   // folder rail and chats list, one shared panel
	Conversation, // message canvas, header area included
	Bar,          // pinned and contextual bars, search field, date pills
	Composer,     // floating composer
	Popup,        // menus and tooltips when they are in-app layers
};

struct FillInputs {
	QColor surface;       // today's opaque palette color for the role
	QColor text;          // primary text drawn on it
	QColor secondaryText; // smallest secondary text drawn on it
	bool dark = false;
};

[[nodiscard]] QColor ComputeFill(Surface surface, const FillInputs &inputs);
[[nodiscard]] QColor BorderColor(const QColor &text);
```

A fill is the role's total coverage over the backdrop, never a layer on top
of another role, which is why `PaintSurface` paints with
`CompositionMode_Source`. `ComputeFill` returns the role color with the
lowest alpha, not below the role's floor, at which both text colors reach
their target over the fill composited on both ends of `AcrylicRange()`: what
native Acrylic actually shows through, 54 to 169 in dark and 132 to 255 in
light. The target is 4.5:1, or the text's contrast on the opaque surface when
that is lower, so material is never less readable than solid mode. Floors
(light / dark) are Window 0.45 / 0.50 and Navigation and Conversation
0.52 / 0.60, chosen on native measurements because Acrylic's own tint sits under
the fill, unlike the exploration's raw browser blur. Bar 0.90, Composer 0.96 and
Popup 0.97 are proposals from its pill, composer and popup fills. The backdrop's
dark mode follows the palette, not night mode, so the two always agree.

Since 2026-11-14 a "Window transparency" slider in chat settings scales the
floors (KV pref `window_material_transparency`, 0 to 100, default 50).
`SetTransparency` stores it and `EffectiveFloor(surface, dark)` replaces
`Floor()` in `ComputeFill` and `ReadableOver`: 0 is opaque, 50 keeps the floors
above and 100 halves them. Popup keeps its own floor. `ComputeFill` still raises
the alpha from that start until both texts reach their target, so the slider
lowers coverage only where the text stays readable. Moving it recomputes the
fills at once. `test_window_material` does not cover it yet.

Telegram's default secondary text (`windowSubTextFg`) is below 4.5:1 even on
its opaque background, so with unchanged text colors every fill would be
opaque. While material is active, C3 therefore raises the contrast of a fixed
list of secondary text palette entries against the role floors, through the
mechanism `Ui::EnsureBubblesReadable` already uses in
`ui/chat/chat_theme_readability.cpp`. The exploration does the same with its
stronger text colors. Results are recomputed on `style::PaletteChanged()` and
on every `ActiveValue()` change. Each adjusted entry has its roles and its
target; the list is under [Adjusted palette entries](#adjusted-palette-entries).

Each adjusted entry is validated on its final role fills. Coverage increases
when the initial floors cannot support the target; an originally 1:1 role
stays opaque. When even opaque role backgrounds cannot share readable text,
the original text is retained and those roles stay opaque.

Successful full main-palette loads, applies and resets call
`Window::Material::PaletteReplaced()` before their notification. Partial
palette changes retain unaffected originals. Rollback, persistence and
per-chat snapshots use `Window::Material::UnadjustedPalette()` so material
adjustments do not become saved theme colors.

`Border(surface)` is `BorderColor` of the role's text in both modes. The
shell's panel frames (C7) use `st::shadowFg` instead while material is
inactive.

### Surface roles (C4)

`Ui::Material` in `ui/ui_material.h`:

```cpp
void PaintFill(QPainter &p, const QRect &rect, const QColor &fill);
void PaintSurface(
	QPainter &p,
	const QRect &rect,
	Surface surface,
	const style::color &solid);
void PaintSurface(
	QPainter &p,
	const QPainterPath &shape,
	Surface surface,
	const style::color &solid);
void SetOpaquePaint(not_null<QWidget*> widget, bool opaqueInSolidMode);
void RepaintOnFillsChanged(not_null<QWidget*> widget);
```

With the Soft Panels layout and `window_ambient_color` on, the Navigation fill
is mixed with the accent and the Conversation fill with the accent too, or,
with `window_ambient_chat_color` on, with the open chat's color (the accent
without a chat). `AmbientFill` in `window_material_fills.cpp`
limits the change of brightness. The text entries are computed against every
color the fill can take, so opening a chat changes no palette entry. A theme
where a color would cost readability or transparency gets no color.

`PaintSurface` paints `solid` when `Active()` is false. When active it paints
the cached `Fill(surface)` with `QPainter::CompositionMode_Source`, so the
alpha reaches the window surface instead of blending over a parent.
`SetOpaquePaint` keeps `WA_OpaquePaintEvent` in solid mode and clears it while
material is active, following `ActiveValue()`.

A widget that sits fully inside a region already painted by its parent's role
paints nothing for its background in material mode; plans name these widgets
explicitly.

### Grabs (C5)

While material is active, animation caches hold content only:
`Ui::Material::GrabScope` makes `PaintSurface` clear role regions during a grab,
`Ui::Material::Grab` and `GrabOpaque` wrap `Ui::GrabWidget` / `Ui::GrabOpaque`
with a transparent background, and each animation owner paints its role once
with `PaintAnimationBackground` before drawing the caches. With material off
these functions call the `lib_ui` grabs unchanged.

Snapshot preparation carries `Ui::Material::Revision()`, covering active-state
changes and fill publications while material is active. `SectionSlideParams`
stamps the departing snapshot; receivers reject a changed revision before
starting, and current animations finish when their appearance changes.
Inactive palette publications retain upstream animation behavior.

Role regions clear previously painted wallpaper as well as omitting material
color. Section owners restore Conversation and the current Composer geometry
before drawing content caches; the classic history retains its pre-hide field
rectangle, and newer sections reuse their composer shape and restriction state.

### Shell geometry (C7)

`Window::SoftPanels`: the pure `Layout` in `window/window_soft_panels_layout.h`
(unit-tested without the app), `PanelFrame` in `window/window_soft_panels.h`:

```cpp
struct LayoutArgs {
	QRect main;        // MainWidget rect, already inset by the outer frame
	int dialogsWidth = 0;
	int thirdWidth = 0;
	bool oneColumn = false;
	int gap = 0;
};

struct Geometry {
	QRect dialogs;      // chats list part of the navigation panel
	QRect conversation; // main section
	QRect third;        // info or tabbed selector column, may be empty
};

[[nodiscard]] Geometry Layout(const LayoutArgs &args);

class PanelFrame; // paints one panel's outside corners and border
```

The navigation panel is the folder rail (a child of the window body, left of
`MainWidget`) plus the chats list (inside `MainWidget`). Together they are one
container with a margin on the left and four rounded corners: with the rail
shown, its own `PanelFrame` rounds the left side and the list's the right.
The conversation and third panels round all corners. `PanelFrame` is a mouse-transparent overlay
that paints the area outside the rounded shape with the Window role and the
thin border on the shape, so panel children need no clipping.

The panels' shadow lies under them. `MainWidget` keeps the panel rectangles,
the rail included, and the window body paints `PaintPanelShadows` after its
Window fill. `PanelFrame` repeats the shadow in its rounded corners, which it
fills itself, and the whole-workspace transition repeats it after its matte.

Section transitions use `Window::SoftPanels::GrabContent(widget, rect)` to
omit stationary panel frames from their snapshots, including captures that
flush pending geometry. The snapshot covers the conversation viewport and
excludes the gaps. Normal captures retain the frame decoration. During
whole-workspace transitions, strokes move with the captured workspace; a
Window-role matte restores gaps and outside corners after compositing.

Sizes live in `window/window_soft_panels.style`: `softPanelsFrame` (margins:
10 on every side), `softPanelsGap` (10), `softPanelsRadius`
(18) and `softPanelsBorderWidth` (1). They
are style values, so they follow the interface scale.

### Element styling (C9–C15)

- Change existing `.style` values or add new style objects in the owning
  area's `.style` file. Never hardcode sizes. Pick radii and insets from
  [DESIGN.md](DESIGN.md), and update it when a value changes.
- Where Soft Panels needs a different value than upstream, add a parallel
  style object (for example `dialogsRowSoftPanels`) and choose between them by
  `SoftPanels()` at the one place the style is passed in. Do not branch inside
  painting code.
- Every background goes through `PaintSurface` with the matching role, or
  paints nothing because a container already does.
- Text and icon colors stay palette keys. Readability is reached by fills and
  by C3's runtime adjustment of existing entries, not by new palette keys, so
  custom and cloud themes work unchanged.
- The selected pill of the rail (C9) and of the open chat row (C10) is
  `[[nodiscard]] QColor Ui::Material::SelectedFill()` in `ui/ui_material.h`:
  `windowBgActive` at alpha 0.12 in light palettes and 0.16 in dark ones,
  painted over the panel in solid and material mode, so the desktop shows
  through it. It comes from `Ui::Material::SelectedTint`. The user chose this
  light tint on 2026-12-23 in place of an opaque pill at 0.30, which they found
  too bright. Content on it keeps its normal, not its `*Active`, colors, from
  entries adjusted to 5.4:1 on the panel, which leaves 4.5:1 on the tint.
  When the selection moves, the fill glides there in 180 ms (V3) with
  `Ui::SelectionGlide`. The owner looks up the target on every paint and draws
  the fill once; the chat list draws it in slices, each clipped to its row. An
  owner that cancels a glide repaints what it covered.

- A tinted button (V8) is the label color at alpha 0.14 in light palettes and
  0.20 in dark ones, 0.22 and 0.28 while hovered or pressed.
  `Window::Material::ComputeButtonTint` makes it from the style's own label
  color and raises the label to 4.5:1 on the hovered tint over every ground
  the button can sit on. The colors are computed when painting and never
  stored, so a theme change needs nothing. It is used by a box's first button
  and by the capsule of the conversation action. A filled button, a button
  whose style has its own fill, one whose label is drawn by a child widget, a
  label with a color override and a plain label button get no tint. Neither
  does any button in a theme where no label color reaches 4.5:1.

### Adjusted palette entries

While material is active, C3 raises each entry until it reaches its target
over the lowest floor among its roles, composited on both ends of the Acrylic range, and
restores it exactly when material turns off. A plan that adds an entry adds
its row here and to C3's table in `window/window_material.cpp`.

| Entries | Roles | Target | Plan |
| --- | --- | --- | --- |
| `windowSubTextFg`, `dialogsTextFg`, `dialogsDateFg`, `dialogsTextFgService`, `historyComposeAreaFgService` | Navigation, Conversation | 4.5:1 | C3 |
| `windowActiveTextFg` | Navigation, Conversation | 4.5:1; 5.4:1 under Soft Panels, which leaves 4.5:1 on the selected folder's tint | C3, C9 |
| `titleButtonFg`, `titleButtonFgActive`, `titleButtonCloseFg`, `titleButtonCloseFgActive` | Window | 3:1 | C8 |
| `titleFg`, `titleFgActive` (the canary build label) | Window | 4.5:1 | C8 |
| `placeholderFg` | Navigation, Bar | 4.5:1 | C10 |
| `dialogsTextFgOver`, `dialogsDateFgOver`, `dialogsTextFgServiceOver` | Navigation | 5.4:1, which leaves 4.5:1 under the row hover tint and on the open chat's tint | C10 |
| `sideBarTextFg`, `sideBarTextFgActive` (the rail without Soft Panels) | Navigation | 4.5:1 | C9 |
| `checkboxFg`, `activeLineFg` | Navigation, Conversation, Popup | 3:1 | C17 |
| `lightButtonFg` | Navigation, Conversation, Popup | 4.5:1 | C17 |
| `menuIconFg`, `cancelIconFg`, `boxTitleCloseFg` | Navigation, Conversation, Popup | 3:1 | C18 |
| `menuIconFgOver`, `cancelIconFgOver`, `boxTitleCloseFgOver` | Navigation, Conversation, Popup | 4.5:1 | C18 |
| `dialogsMenuIconFg`, `sideBarIconFg`, `sideBarIconFgActive` | Navigation | 3:1 | C18 |
| `dialogsMenuIconFgOver` | Navigation | 4.5:1 | C18 |
| `historyComposeIconFg`, `historyReplyCancelFg` | Composer | 3:1 | C18 |
| `historyComposeIconFgOver`, `historyReplyCancelFgOver` | Composer | 4.5:1 | C18 |
| `emojiIconFg`, `smallCloseIconFg` | Popup | 3:1 | C18 |
| `smallCloseIconFgOver` | Popup | 4.5:1 | C18 |

Service messages, date pills and the unread bar are not palette entries here:
C13 overrides them per chat style, and only while the material chat background
is on.

### Conversation bars and chat background (C11)

`ui/ui_material_bars.*` (`td_ui`) adds these to `Ui::Material`: `BarMargins()`,
`BarPillRect(row)`, `BarContentWidth(rowWidth)`, `BarRowHeight(contentHeight)`,
`BarShadowGeometry(regular)`, `PaintBar(p, row, clip, solid, rowSurface)`,
`PaintBarContent(p, rect, solid)`, `CreateBarContent(row)` and
`AddBarFrame(row)`. They are separate from `ui_material.cpp` because they read
generated styles. The sizes are `softPanelsBarMargins` and
`softPanelsBarRadius` in `window/window_soft_panels.style`.
`Window::SoftPanels` adds `TopBarHeight()`, `TopBarShift()` and
`TopBarShadowHeight()`; the header height is `softPanelsTopBarHeight`.
`Window::Material` adds
`ChatBackgroundEnabled()`, `SetChatBackgroundEnabled(bool)`,
`ChatBackgroundActive()` (enabled and `Active()`) and
`ChatBackgroundActiveValue()`.

### Chat colors on the material background (C13)

`Ui::ChatStyle` gains `applyServiceColors(const ServiceColors&)`, which sets
the service background, selected background and text and the unread bar's
background, border and text, copies the four history scroll colors from the
main palette, and then calls `resetPaletteCaches()`. `reapplyPalette(palette)`
restores the chat theme's palette, or the main one when there is none.
`Window::Material::ComputeChatColors` (`window/window_material_fills.h`) makes
the colors. Under Soft Panels they are the soft hover tint over the
Conversation fill, at 0.55 opacity, with text raised to 4.5:1; otherwise they
are the Bar fill. The unread bubble takes its own
accent mix and an accent line; `ChatStyle::softService()` tells whether the
soft colors are on. While `ChatBackgroundActive()`,
`Window::SessionController::applyMaterialChatColors()` applies them, also when
another chat's ambient color replaces the fill (`Ui::Material::FillReplaced()`);
when it turns off, it calls `reapplyPalette` once.

A soft pill over messages or pictures needs `ChatStyle::paintServiceGround(p,
rect, radius)` below it: the Conversation color at 0.92, nothing when the soft
colors are off. The floating date, the floating topic bar, the time pill beside
media without a bubble, the round video status and the sensitive tag use it.
`ChatStyle::serviceIconOverride()` colors the icons of that time pill. The plan's three separate setters
were replaced by this one function; see
[messages checks](checks/messages.md#changes-from-the-plan).

### Popup radius (C14)

`[[nodiscard]] int Ui::PopupPanelRadius()` in `ui/chat/chat_style_radius.h`
returns `st::softPanelsPopupRadius` (12) under Soft Panels and
`st::emojiPanRadius` (8) otherwise. It replaces the direct reads of
`st::emojiPanRadius` in transient surfaces; the lock and sign-in cards (C15)
use `softPanelsPopupRadius` directly.

### Toolkit fork hooks

Every `lib_ui` change is one of these hooks. Unset, each one leaves upstream
behavior unchanged.

| Hook | Set by | Plan |
| --- | --- | --- |
| `RpWindow::setTitleBackgroundPainter(Fn<void(QPainter&, const QRect&)>)` | `MainWindow::initHook()` when `Capable()` | C8 |
| `SideBarButton::setBackgroundPainter`, `setIconColors`, and the `pillMargins` and `pillRadius` style values of `SideBarButton` and `SettingsButton` | parallel styles and `FiltersMenu`, under `SoftPanels()` | C9 |
| `Ui::SetMainMenuFloat(MainMenuFloat)`: the gaps around the open main menu and its shadow. It replaced `SetMainMenuCornerRadius` on 2026-12-28; see [the floating main menu](checks/navigation-rail.md#floating-main-menu-2026-12-28) | startup and palette changes, from `SoftPanels()` | C9 |
| `Ui::Menu::PaintItemBackground`, `Ui::Menu::ItemRippleMask` | every menu item, read from `SoftControls()` | C14 |
| No separate menu flag: `PopupMenu` and `Ui::Menu::PaintItemBackground` read `Ui::SoftControls()` (C17) for the 12 px menu radius and every rounded item highlight, tdesktop's own items included. The plan's `SetSoftMenus` was not added; see [transient surfaces checks](checks/transient-surfaces.md) | startup, from `SoftPanels()` | C14 |
| `Ui::Platform::SetPopupBackdrop(bool enabled, float64 fillOpacity)` | the popup setting and `ActiveValue()`, with the 80 % popup fill | C14 |
| `Ui::SetSoftControls(bool)`, `Ui::SetSoftControlHover(QColor)`, `Ui::ControlFill(const style::color&)` | startup, from `SoftPanels()`; the hover on every palette change | C17 |
| `Ui::SetSeparatePanelRadius(int)` / `Ui::SeparatePanelRadius()` | startup, from `SoftPanels()` | C19 |
| `Ui::SetSoftButtonRadius(int)`, `Ui::ButtonRadius(int styleRadius, int height)`: the corner of every `RoundButton` whose style sets none, never more than half its height | `Window::SoftPanels::RefreshSoftControls()`, from `SoftPanels()`, with `softPanelsButtonRadius` | V8 |
| `Ui::SetSoftButtonTint(resolver)`, `Ui::TintForButton(const QColor &label)`, `RoundButton::setSoftTinted(bool)`: a tint and a readable label for a box's first button, at least `softButtonMinWidth` wide | the same place; `BoxLayerWidget` marks the button | V8 |
| Style fields `RoundButton.minWidth` and `FlatButton.capsuleHeight`, `capsulePadding`, all 0 upstream, and `FlatButton.capsuleOverOnly`, off upstream: the tint shows only under the pointer or while pressed | the parallel sign-in, lock and compose styles, chosen under `SoftPanels()` | V8 |
| `Ui::SetSoftBoxButtonHeight(int)`, `Ui::BoxButtonHeight(int styleHeight)`, `RoundButton::setBoxButton(bool)`: the largest height of a button at the bottom of a box. `Ui::ButtonRadius` also raises an old 6 or 8 px corner to the soft one | `Window::SoftPanels::RefreshSoftControls()`, with `softPanelsBoxButtonHeight`; `BoxLayerWidget` marks its buttons | V8, [second round](plans/2026-12-24-polish-buttons-second.md) |
| No setter: `Ui::ControlFill` gives the section bars of a search (`searchedBarBg`) the hover color under `SoftControls()` | startup, from `SoftPanels()` | [Newer screens](plans/2026-12-24-polish-newer-screens.md) |
| No setter: `SlideWrap` opens and closes on `anim::easeOutCubic` in place of `anim::linear` when `Ui::SoftControls()` is set | startup, from `SoftPanels()` | V3 |
| `Ui::SetAdvancedMotion(bool)`, `Ui::AdvancedMotion()`, `Ui::AdvancedMotionValue()`: the one answer new movement asks, false until set. The same new file, `ui/effects/soft_motion`, holds `Ui::SpringValue`, `Ui::SpringStep` and `Ui::Spring`; nothing upstream reads them | `Window::Motion`, from the `advanced_animations` pref, `SoftPanels()`, `anim::Disabled()` and Windows' "Animation effects", again on every change of the last two | [A1](plans/2026-12-24-animation-switch.md) |
| `Ui::SetSoftToastRise(int)`, `Ui::SoftToastRise()`: how far a toast in the middle of the window rises as it appears and sinks as it leaves, 0 upstream | startup, from `st::softPanelsToastRise` when `SoftPanels()` | [A2](plans/2026-12-24-animation-pacing.md) |
| No setter: a `FlatButton` with a capsule shrinks to 97% while held when `Ui::AdvancedMotion()` is true | `Window::Motion` | [A3](plans/2026-12-24-animation-small.md) |
| No setter: the layer stack paints a box's cached picture scaled from 96% by its fade when `Ui::AdvancedMotion()` is true | `Window::Motion` | [A4](plans/2026-12-24-animation-larger.md) |
| No setter: under `Ui::SoftControls()` the line of a `DiscreteSlider`, a toast's fade-in and a layer's fade run on `anim::easeOutCubic` in place of `anim::linear`, a toast leaves in 160 ms and a layer closes in 130 ms when it gave no duration and no main menu is shown | startup, from `SoftPanels()` | [A2](plans/2026-12-24-animation-pacing.md) |

### Settings and switches

| Name | Kind and place | Default | Applies | Plan |
| --- | --- | --- | --- | --- |
| `window_material`, "Use window transparency" | KV pref, Advanced > Window title bar, when the system supports it | On (off before C15) | After restart | C2; replaces the Phase 1 option |
| `soft_panels_layout`, "Use Soft Panels layout" | KV pref, Advanced > Window title bar, Windows only | On | After restart | C7 added it as the `soft-panels-layout` option; C15 promoted it. When the pref is unset, the old option's stored value is read once |
| `popup_material`, "Use transparency in menus" | KV pref, Advanced > Window title bar, only when `Capable()` | On | After restart | C14 added it as the `popup-material-prototype` option; C15 promoted it after the go record. Migrated once like the layout |
| `window_material_chat_background`, "Show window material behind messages" | KV pref, Chat settings, only when `Capable()` | On (off before C15) | Live | C11 |
| `window_ambient_color`, "Soft color in panels and lock screen" | KV pref, Chat settings, only with the Soft Panels layout | On | Live | V5 |
| `window_ambient_chat_color`, "Tint each chat with its own color" | KV pref, Chat settings under the soft color switch, shown only while that one is on | Off | Live | Added 2026-12-27 after the plans, at the user's request; until then the chat's color was part of the soft color |
| `window_material_transparency`, "Window transparency" | KV pref holding 0 to 100, slider in Chat settings, only when `Capable()` | 50 | Live | Added 2026-11-14 after the plans; see [Material fills](#material-fills-c3) |
| `app_icon`, "App icon" | KV pref holding the icon's family and colour, such as `spark_lime`; a grid of 20 icons in Chat settings, Windows only | Unset, which is Default (J4) | Live for the window and tray; Start menu, desktop and pinned taskbar shortcuts follow in the background and are rechecked on each start while an icon other than Default is chosen | Added 2026-11-29 after the plans; `Window::AppIcons()` lists the icons |
| `advanced_animations`, "Advanced animations" | KV pref, a switch in Settings > Advanced > Battery and Animations, only with the Soft Panels layout. Locked while "Interface animations" is unchecked or a battery saving mode forces animations off | On | Live, on Save | [A1](plans/2026-12-24-animation-switch.md). Read only through `Ui::AdvancedMotion()`, which is also false with the layout off, with animations off and with Windows' "Animation effects" off |

The two old options stay registered but unlisted, so a value stored by an
older build is read once into the new pref. Every pref of this table except
`window_ambient_color` and `window_ambient_chat_color`, seven in all, survives
`Settings::resetOnLastLogout`, which clears every other pref when the last
account logs out, and on every start of a profile with no account.

## Cross-cutting rules

| Concern | Rule | Checked by |
| --- | --- | --- |
| Behavior | No action, menu, shortcut or state is removed or moved behind a different gesture. | Each plan's behavior checklist |
| Palette changes | Fills, borders and opaque attributes update on `style::PaletteChanged()` and night mode without restart. | C3 unit tests, C16 matrix |
| Runtime fallback | Turning off transparency effects or turning on high contrast switches to solid mode live. | C2 task, C16 matrix |
| Interface scale and DPI | All sizes are style values; panel shapes are anti-aliased paths at device pixel ratio. | C16 screenshots at 100–200% |
| RTL | Geometry uses `setGeometryToLeft` / `myrtlrect` like the code it replaces. | C16 matrix |
| Accessibility | Keyboard focus rings stay visible on every fill; contrast measured on native screenshots. | C16 contrast tool |
| Performance | No live blur inside the app; translucent regions are painted once. | C1 matrix, C7 scroll check |
| GPU children | Video, calls and Mini App surfaces keep opaque fills under them. | C1 matrix, C13 task |
| Rebase hygiene | New logic in new files; existing files get role calls and style object switches only; one area per commit. | Code review |
| Platform guards | Windows code under `platform/win/` or `#ifdef Q_OS_WIN`; other platforms see `Capable() == false` and `SoftPanels() == false`. | Build on Windows; code review for others |
| Comments | Repository comment ration applies to product code; rationale belongs in these documents. | Hooks |

## What a Phase 1 no-go changes

| Phase 1 result | Change |
| --- | --- |
| Go with Acrylic | Plans apply as written. |
| Mica matches the mockup better | C1 sets the Mica backdrop type; C3 floors are re-measured. |
| Backdrop fails with the QRhi backing store | C2 gains a task to create the main window without QRhi; repeat Phase 1 checks. |
| Backdrop impossible | C1 and C2's backdrop tasks are dropped; `Capable()` is always false; C3–C15 still deliver Soft Panels in solid mode. |

## How to use the plans

Each component plan follows the Phase 1 plan's format: header, global
constraints, review focus, then tasks with files, interfaces, steps and a
commit. Plans name exact new files and functions; for existing code they name
functions and style keys, never line numbers. Steps that touch `lib_ui` say to
recheck the named function at the pinned submodule commit first, because this
survey could not read it.

Execute one plan at a time, in the order above, with
superpowers:subagent-driven-development or superpowers:executing-plans.
Before starting a plan, reread its "Depends on" results: a plan written now
may need small corrections from what earlier phases found, and those
corrections are made in the plan before execution.
