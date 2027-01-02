<p align="center">
  <img src="Telegram/Resources/art/icon256.png" width="128" alt="Ruho icon: the letter R drawn as a glowing line that is also a cat">
</p>

<h1 align="center">Ruho</h1>

<h3 align="center">modern UI for Telegram</h3>

<p align="center">
  Telegram for Windows 11 in a new outfit: frosted glass, rounded panels and
  smooth movement.<br>
  Same chats, same account, same Telegram. It just looks at home on Windows 11.
</p>

<p align="center">
  <a href="https://github.com/KakunArtem/Lumigram/releases"><b>Download</b></a> ·
  <a href="#install-it">Install</a> ·
  <a href="#questions">Questions</a> ·
  <a href="https://github.com/KakunArtem/Lumigram/issues">Report a problem</a>
</p>

<p align="center">
  <a href="https://github.com/KakunArtem/Lumigram/actions/workflows/win.yml"><img src="https://github.com/KakunArtem/Lumigram/actions/workflows/win.yml/badge.svg?branch=dev" alt="Windows build"></a>
</p>

> [!NOTE]
> Ruho is an **unofficial** app. It is built on the open source code of
> [Telegram Desktop](https://github.com/telegramdesktop/tdesktop) but is not made
> or endorsed by Telegram. It talks to the same Telegram servers, so your chats
> and contacts work exactly as they do in any other Telegram app.

Ruho is a modern UI for Telegram, not a new messenger. Everything Telegram
does stays as it is; what changes is how it looks and feels on Windows 11.
The name is Croatian for "garb": the same Telegram, in new clothes.

Ruho was called Lumigram until January 2027. It is the same app, and it
installs over Lumigram without signing you out.

## How it looks

Ruho works with every Telegram theme, light or dark, including the
custom themes from Telegram's theme catalog. It can also follow Windows: set
**Settings → Chat Settings → Auto-night mode** to **System**, and Ruho
switches between light and dark whenever Windows does.

### Light

![Ruho in a light theme](docs/assets/ruho-light.png)

Bright and airy. The frosted glass lets your desktop show through as a soft
blue-gray haze. The chat list and the open chat each sit on their own
rounded panel, and your messages are pale blue bubbles with dark text.
Shown here with a blue custom theme from Telegram's theme catalog.

### Dark

![Ruho in a dark theme](docs/assets/ruho-dark.png)

Deep blue-gray glass that's easy on the eyes at night. Messages are blue
bubbles with light text, while links, read ticks and unread counters keep
their accent colors so they still stand out. Shown here with Telegram's
built-in **Tinted** night theme.

<sub>Screenshots taken on Windows 11. The chats, names and messages shown are
made up. The frosted background takes its colors from whatever is behind the
window, so yours will look a little different.</sub>

## Features

Everything you know from Telegram Desktop is here: chats, groups, channels,
calls, stickers, folders and all your cloud history. On top of that, Ruho
gives it a Windows 11 look.

### Frosted glass windows

The main window uses Windows 11's frosted glass, called Acrylic. Your
wallpaper and the windows behind Ruho show through softly, blurred and
tinted, so the app blends into your desktop instead of sitting on it like a
solid block. The chat area gets a lighter frosted layer too, so messages stay
easy to read.

### Frosted menus

Right-click menus and other pop-up menus get the same frosted glass and
appear instantly, much like the Windows 11 menus in File Explorer.

### Soft Panels layout

Settings, the main menu, and the share and forward windows are grouped into
rounded cards with space between them, instead of long flat lists with lines.
Related options sit together on one card, so screens are easier to scan.

### Rounded chat list and header

Folder tabs above the chat list are pills, the chat header sits on its own
soft bar, and the message bar at the bottom is a rounded field. Unread
counters for muted chats are toned down so the chats you care about stand
out.

### Two panels, a hint of color

The chat list is a panel of its own, with a thin border and round corners,
next to the open chat. The open chat and the chosen folder wear a light tint
of your accent color instead of a solid block. The chat header shows the
chat's picture next to its name, and folders have line icons, with a filled
one for the folder you're in.

With the frosted glass on, the chat panel also takes a faint tint of the open
chat's color, and the chat list a tint of your accent color.

### Small bars that float

![A channel with the unread messages mark and a small floating bar at the bottom](docs/assets/ruho-channel.png)

Join, Unmute and similar actions are a small floating bar instead of a strip
across the window, also in topics, comments, pinned messages and search in a
chat. The unread messages mark is an accent bubble on a thin line. Date
pills, service messages and "Select a chat" are soft tints of the panel. The
message field, the floating date and the jump buttons sit on a gentle shadow.

### Smooth movement

![The Power Usage box with the Advanced animations switch](docs/assets/ruho-animations.png)

Things glide into place instead of snapping:

- The highlight glides from one chat or folder to the next.
- A chat that changes its place in the list slides there.
- Dialogs grow slightly as they fade in, and close faster.
- The reply, edit and forward strip above the message field slides open and
  closed.
- With the frosted glass on, going to a screen or back is a short move and a
  fade.

It is on from the start. It steps aside in battery saving mode and when
animation effects are off in Windows (see
[Change the look](#change-the-look)).

### Select several chats

![Three chats selected, with pin, archive, mute and read buttons above the chat list](docs/assets/ruho-select.png)

Hold Shift and click chats, or right-click one and choose **Select chats**.
Then pin, archive, mute or mark them as read together, with more actions in
the menu. The bar that replaces the search field sits on the same panel as
the chat list.

### Share and forward without the clutter

Sharing or forwarding a message opens a cleaner window: a rounded list of
chats, a search field that blends in, and a comment field with the send
button built into it. In paid chats the button also shows the price in Stars.

### Rounded notifications

New message pop-ups in the corner of the screen are rounded cards that match
the rest of the app. You can pick which corner they appear in, and Ruho
shows you a preview.

### Quieter scroll bars

Scroll bars stay thin and out of the way, then grow when you point at them so
they're easy to grab.

### Your own app icon

Pick from 20 app icons, from plain paper to frosted glass. The
taskbar, the Start menu, the desktop shortcut and the icon next to
the clock all switch together (see [App icon](#app-icon)).

### Always current

Ruho follows every Telegram Desktop release. New Telegram features
arrive here too, usually within a week. The
[Releases page](https://github.com/KakunArtem/Lumigram/releases) lists what
is new in each version.

### Your choice

The frosted glass, the Soft Panels layout, the soft color and the smooth
movement can each be turned off (see [Change the look](#change-the-look)).

## Install it

You need **Windows 11, 64-bit**. Windows 10 may work, but the see-through
effects need Windows 11, and Windows 10 isn't tested.

1. Open the [Releases page](https://github.com/KakunArtem/Lumigram/releases)
   and download the newest `Ruho-Setup-x64-….exe`.
2. Run it. Windows may show **"Windows protected your PC"** because the
   installer isn't signed yet. Click **More info**, then **Run anyway**.
3. Follow the setup steps. Ruho installs for your Windows user only, so it
   doesn't ask for administrator rights.
4. Open Ruho and sign in with your Telegram account. You can scan the QR
   code with Telegram on your phone (**Settings → Devices → Link Desktop
   Device**), or sign in with your phone number.

Coming from Lumigram? Install Ruho over it. You stay signed in and keep your
settings, and the Start menu and desktop shortcuts change to Ruho. If Lumigram
was pinned to your taskbar, pin Ruho again.

Already using Telegram Desktop? You can keep it. Ruho is a separate app
with its own settings, so both can run side by side. Each one shows up as its
own device in **Settings → Devices** on your phone.

## Change the look

Open **Settings → Advanced** and look for these switches:

| Switch | What it does |
| --- | --- |
| Use window transparency | Frosted glass behind the main window |
| Use Soft Panels layout | Rounded cards in settings, menus and dialogs |
| Use transparency in menus | Frosted glass behind right-click and other menus |

Two more switches live elsewhere:

| Switch | Where | What it does |
| --- | --- | --- |
| Soft color in panels and lock screen | Settings → Chat Settings | The faint tint of the open chat's color and of your accent color |
| Advanced animations | Settings → Advanced → Battery and Animations | The smooth movement of highlights, chats, dialogs and screens |

Three experiments wait under **Settings → Advanced → Experimental settings**.
They are off by default, and each needs **Advanced animations** on:

- **Fade menu items in.**
- **Open photos from their place.** A single photo grows from the message
  into the viewer and returns on Escape.
- **Smooth mouse wheel scrolling.**

Want new message pop-ups to look like Windows' own? Turn on **Use Windows
notifications** in **Settings → Notifications**.

### App icon

Open **Settings → Chat Settings** and find **App icon**, just below the
theme tiles. You can also type "icon" in the settings search. Click an
icon to use it:

- Ruho's window and the icon next to the clock change right away.
- Ruho's shortcuts in the Start menu, on the desktop and pinned to
  the taskbar follow a moment later. Ruho checks them again each
  time it starts, so they keep your icon after an update.
- Script and Spark come with their own matching icon next to the clock.
  The other styles use the standard one.

To go back to the original icon, pick **Default**. Your choice stays
when you sign out.

| Style | What it looks like | Colors | |
| --- | --- | --- | --- |
| Default | A glowing R that is also a cat, on a dark tile, lit in cyan and violet | | <img src="Telegram/Resources/art/icon256.png" width="48" alt="Default"> |
| Paper | The plain cat R, black on white or white on black | White, Black | <img src="Telegram/Resources/art/app_icons/paper_white_256.png" width="48" alt="Paper, White"> <img src="Telegram/Resources/art/app_icons/paper_black_256.png" width="48" alt="Paper, Black"> |
| Script | A handwritten R drawn in one stroke | Black, White, Ember | <img src="Telegram/Resources/art/app_icons/script_black_256.png" width="48" alt="Script, Black"> <img src="Telegram/Resources/art/app_icons/script_white_256.png" width="48" alt="Script, White"> <img src="Telegram/Resources/art/app_icons/script_ember_256.png" width="48" alt="Script, Ember"> |
| Flat | A bold cat R on a solid color tile | Ember, Violet, Coral, Lime | <img src="Telegram/Resources/art/app_icons/flat_ember_256.png" width="48" alt="Flat, Ember"> <img src="Telegram/Resources/art/app_icons/flat_violet_256.png" width="48" alt="Flat, Violet"> <img src="Telegram/Resources/art/app_icons/flat_coral_256.png" width="48" alt="Flat, Coral"> <img src="Telegram/Resources/art/app_icons/flat_lime_256.png" width="48" alt="Flat, Lime"> |
| Spark | A white cat R on a dark tile, with one colored dot | Ember, Lime, Coral, Violet | <img src="Telegram/Resources/art/app_icons/spark_ember_256.png" width="48" alt="Spark, Ember"> <img src="Telegram/Resources/art/app_icons/spark_lime_256.png" width="48" alt="Spark, Lime"> <img src="Telegram/Resources/art/app_icons/spark_coral_256.png" width="48" alt="Spark, Coral"> <img src="Telegram/Resources/art/app_icons/spark_violet_256.png" width="48" alt="Spark, Violet"> |
| Bloom | A white cat R over a soft glow of color | Violet, Ember, Lime | <img src="Telegram/Resources/art/app_icons/bloom_violet_256.png" width="48" alt="Bloom, Violet"> <img src="Telegram/Resources/art/app_icons/bloom_ember_256.png" width="48" alt="Bloom, Ember"> <img src="Telegram/Resources/art/app_icons/bloom_lime_256.png" width="48" alt="Bloom, Lime"> |
| Glass | A glass cat R on a color tile | Violet, Ember, Graphite | <img src="Telegram/Resources/art/app_icons/glass_violet_256.png" width="48" alt="Glass, Violet"> <img src="Telegram/Resources/art/app_icons/glass_ember_256.png" width="48" alt="Glass, Ember"> <img src="Telegram/Resources/art/app_icons/glass_graphite_256.png" width="48" alt="Glass, Graphite"> |

## Update or remove it

- **Updating:** Ruho doesn't update itself yet. When a new version appears
  on the [Releases page](https://github.com/KakunArtem/Lumigram/releases),
  download it and install it over the old one. You stay signed in and keep
  your settings.
- **Removing:** go to **Windows Settings → Apps → Installed apps**, find
  **Ruho** and choose **Uninstall**. Your chats stay safe in your Telegram
  account.

## Questions

**Is my data safe?**
Ruho uses the same Telegram servers and the same encryption as the
official apps. Messages go straight between your PC and Telegram. All of the
code is public in this repository, so anyone can check what it does.

**Do I need a new Telegram account?**
No. Sign in with the account you already have.

**Something looks wrong or doesn't work.**
Please [open an issue](https://github.com/KakunArtem/Lumigram/issues) and
add a screenshot if you can. If the problem is with the look, try turning the
switch from [Change the look](#change-the-look) off and on again, and say in
the issue whether that changed anything.

## For developers

Ruho is Telegram Desktop (C++ and Qt 6) plus a set of Windows 11 changes.
The UI changes live partly in this repository and partly in our fork of
[lib_ui](https://github.com/KakunArtem/lib_ui) (branch `soft-panels`), which
is included as the `Telegram/lib_ui` submodule.

- **Build it:** follow [Building on Windows](docs/building-win.md). The main
  branch is `dev`. Like any Telegram app, you need your own
  [API credentials](docs/api_credentials.md).
- **Design notes:** the redesign plans and decisions are in
  [docs/ui-modernization](docs/ui-modernization/architecture.md).
- **Staying current:** new Telegram Desktop releases are merged into `dev`
  through `sync/<version>` pull requests.

### Editing the icons

Every app icon is drawn as an SVG, plus a simpler `_small.svg` used at
32 px and below. The default icon is `Telegram/Resources/art/icon.svg`,
and the icons in the picker are `<style>_<color>.svg` in
`Telegram/Resources/art/app_icons`. After changing an SVG, render its PNG
and ICO files again (this needs Microsoft Edge):

```powershell
powershell -ExecutionPolicy Bypass -File Telegram\build\app_icons.ps1
```

Add `-ChoicesOnly` to render only the picker's icons and skip the default
icon and the Microsoft Store tiles.

The tray icons are in `Telegram/Resources/icons`.
`Telegram\build\tray_icons.ps1` writes the default `tray_monochrome*.svg`;
`tray_script.svg` and `tray_spark.svg` are edited by hand.

To add an icon to the picker, after rendering it:

1. List its `.ico` in `Telegram/Resources/winrc/Telegram.rc`. The
   numbers start at 201 and follow the picker's order.
2. List its `_256.png` and `_256_no_margin.png` in
   `Telegram/Resources/qrc/telegram/telegram.qrc`.
3. Add its style or color to `Telegram/SourceFiles/window/window_app_icons.cpp`,
   and any new name to `Telegram/Resources/langs/lang.strings`.

## Code signing policy

Releases are built from this repository on GitHub's own servers. Signing goes
through SignPath Foundation: free code signing provided by
[SignPath.io](https://about.signpath.io), certificate by
[SignPath Foundation](https://signpath.org). The application is pending, so
releases are unsigned for now. Who builds, reviews and approves releases, and
what Ruho sends over the network, is in the
[code signing policy](CODE_SIGNING_POLICY.md).

## License and credits

Ruho is free software under the
[GNU General Public License v3](LICENSE) with the OpenSSL exception, the same
license as Telegram Desktop (see [LEGAL](LEGAL)).

The app itself is the work of the
[Telegram Desktop](https://github.com/telegramdesktop/tdesktop) authors and
the libraries below. Telegram is a trademark of Telegram FZ-LLC; Ruho is
not affiliated with it.

<details>
<summary>Third-party libraries and their licenses</summary>

* Qt 6 ([LGPL](http://doc.qt.io/qt-6/lgpl.html)), slightly patched
* OpenSSL 3.2.1 ([Apache License 2.0](https://openssl-library.org/source/license/apache-license-2.0.txt))
* WebRTC ([New BSD License](https://github.com/desktop-app/tg_owt/blob/master/LICENSE))
* zlib ([zlib License](http://www.zlib.net/zlib_license.html))
* LZMA SDK 9.20 ([public domain](http://www.7-zip.org/sdk.html))
* liblzma ([public domain](http://tukaani.org/xz/))
* Google Breakpad ([License](https://chromium.googlesource.com/breakpad/breakpad/+/master/LICENSE))
* Google Crashpad ([Apache License 2.0](https://chromium.googlesource.com/crashpad/crashpad/+/master/LICENSE))
* GYP ([BSD License](https://github.com/bnoordhuis/gyp/blob/master/LICENSE))
* Ninja ([Apache License 2.0](https://github.com/ninja-build/ninja/blob/master/COPYING))
* OpenAL Soft ([LGPL](https://github.com/kcat/openal-soft/blob/master/COPYING))
* Opus codec ([BSD License](http://www.opus-codec.org/license/))
* FFmpeg ([LGPL](https://www.ffmpeg.org/legal.html))
* Guideline Support Library ([MIT License](https://github.com/Microsoft/GSL/blob/master/LICENSE))
* Range-v3 ([Boost License](https://github.com/ericniebler/range-v3/blob/master/LICENSE.txt))
* Open Sans font ([Apache License 2.0](http://www.apache.org/licenses/LICENSE-2.0.html))
* Vazirmatn font ([SIL Open Font License 1.1](https://github.com/rastikerdar/vazirmatn/blob/master/OFL.txt))
* Emoji alpha codes ([MIT License](https://github.com/joypixels/emoji-toolkit/blob/master/extras/alpha-codes/LICENSE.md))
* xxHash ([BSD License](https://github.com/Cyan4973/xxHash/blob/dev/LICENSE))
* QR Code generator ([MIT License](https://github.com/nayuki/QR-Code-generator#license))
* CMake ([New BSD License](https://github.com/Kitware/CMake/blob/master/Copyright.txt))
* Hunspell ([LGPL](https://github.com/hunspell/hunspell/blob/master/COPYING.LESSER))
* zxcvbn-c ([MIT License](https://github.com/tsyrogit/zxcvbn-c/blob/master/LICENSE.txt))
* twidget ([BSD 3-Clause License](https://github.com/TelegramMessenger/twidget/blob/main/LICENSE))
* litehtml ([BSD 3-Clause License](https://github.com/litehtml/litehtml/blob/master/LICENSE))
* Gumbo ([Apache License 2.0](https://github.com/google/gumbo-parser/blob/master/COPYING))
* Nova ([Mozilla Public License 2.0](https://github.com/trynova/nova/blob/main/LICENSE.md))
* FrequencyWords by Hermit Dave ([Creative Commons Attribution-ShareAlike 4.0](https://creativecommons.org/licenses/by-sa/4.0/))

</details>
