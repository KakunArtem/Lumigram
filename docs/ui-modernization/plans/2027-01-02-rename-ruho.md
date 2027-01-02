# Rename to Ruho: plan

Date: 2027-01-02. Status: Tasks 1, 2, 3, 5 and 6 are done in the checkout the
same day, after the user's "go ahead with the rename in the code", and the
[icons](../polish-references/app-icon/README.md) are drawn; Task 4 and the
steps outside the repository are open. The user chose the
name on 2027-01-02 from the [three finalists](../polish-references/app-name/README.md):
"Let's do rebranding to Ruho". The line "modern UI for Telegram" goes with the
name.

The inventory below was read from the checkout on 2027-01-02 with a
case-insensitive search for "Lumigram" over tracked files: 28 files outside
this directory, plus 23 here.

## What must not break

- **Nobody is signed out.** An installed copy keeps its data next to the
  program, in `%APPDATA%\Lumigram`: `Logs::start()` in `logs.cpp` tries the
  program's folder first, and the installer puts the program there. The
  installer's `AppId` stays the same, so Inno Setup installs Ruho over the
  existing folder and the data stays where it is. New installs go to
  `%APPDATA%\Ruho`.
- **No second copy is left behind.** The installer removes the old
  `Lumigram.exe` and the old shortcuts.
- **Telegram behavior is unchanged.** Only names, file names and identifiers
  change.

## Decisions for the user

| # | Question | Proposal |
| --- | --- | --- |
| 1 | Rename the GitHub repository to `Ruho`? | Yes. GitHub redirects the old address. Only the user can do it. |
| 2 | Change the Windows app identity `Lumigram.Lumigram`? | Yes, to `Ruho.Ruho`. A taskbar pin has to be made again once either way, because the program file is renamed. Windows forgets the per-app notification settings once. |
| 3 | Rename the Microsoft Store package? | Only after "Ruho" is reserved in Partner Center. Until then Task 4 waits. |
| 4 | Where the line "modern UI for Telegram" appears. | Under the title in the README, in the repository description, in release titles and in the Store description. Not inside the app's title: Telegram's API terms restrict "Telegram" in a title. |
| 5 | Release tags. | `ruho-v<version>-<label>` from the next release. Old `lumigram-v…` tags stay. |

## Tasks

Each task is one commit. Tasks 1 to 3 land together in one build; a build
between them would be half renamed.

### Task 1: the app's identity in code

| File | Change |
| --- | --- |
| `Telegram/SourceFiles/core/version.h` | `AppName` and `AppFile` to "Ruho". `AppId` and `AppNameOld` stay. |
| `Telegram/CMakeLists.txt` | `output_name` "Lumigram" to "Ruho" on Windows, and the same name in the `output_folder` test. |
| `Telegram/Resources/winrc/Telegram.rc` | `CompanyName`, `FileDescription`, `ProductName`. |
| `Telegram/SourceFiles/core/launcher.cpp` | `setApplicationName`. |
| `Telegram/SourceFiles/_other/updater_win.cpp` | Three `Lumigram.exe` literals. |
| `Telegram/SourceFiles/_other/startup_task_win.cpp` | One `Lumigram.exe` literal. |
| `Telegram/SourceFiles/platform/win/windows_app_user_model_id.cpp` | `AppUserModelIdBase`, both variants (decision 2). |
| `Telegram/SourceFiles/core/crash_report_window.cpp` | Seven texts. |
| `Telegram/SourceFiles/boxes/about_box.cpp` | One text. |

Everything else in the app reads `AppName` or `AppFile` (window title, tray,
notifications, main menu, start screen, About box, shortcuts, the autostart
shortcut, the spellchecker folder) and follows without an edit.

### Task 2: the app's sentences

`Telegram/Resources/langs/lang.strings`: 26 lines name Lumigram, among them
the tray menu, the start screen text, "Update Lumigram", autostart and the
passcode texts. Replace the name only.

### Task 3: the installer and the move from Lumigram

| File | Change |
| --- | --- |
| `Telegram/build/setup.iss` | The five name defines, `UninstallDisplayIcon` and the `[Files]` source. `MyAppId` stays. |
| `Telegram/build/setup.iss` | `UsePreviousGroup=no`, so the Start menu folder is "Ruho" on an upgrade as well. |
| `Telegram/build/setup.iss` | A new `[InstallDelete]` section: `{app}\Lumigram.exe`, the Start menu folder "Lumigram", `{userdesktop}\Lumigram.lnk` and `{userstartup}\Lumigram.lnk`. |
| `Telegram/build/setup.iss` | If `{userstartup}\Lumigram.lnk` existed, create `{userstartup}\Ruho.lnk`, so "Launch when system starts" stays on. |
| `Telegram/build/make_installer.ps1` | `Lumigram.exe` and the `Lumigram-Setup-x64-` file name. |

The "Send to" entry is carried over the same way as autostart. Before it
installs, the installer asks a running Lumigram to quit with `-quit`, because
Windows' own check only closes programs whose files are being replaced.

Not handled, on purpose: a pin on the taskbar points at the old file and has
to be made again. The release notes say so.

A copy installed into a folder it cannot write to keeps its data in
`%APPDATA%\Lumigram` and would start signed out, because that path follows
`AppName`. This is rare with a per-user install; the release notes tell such
a user to rename the folder to `Ruho`.

### Task 4: the Microsoft Store package (waits for decision 3)

| File | Change |
| --- | --- |
| `Telegram/Resources/uwp/AppX/AppxManifest.xml` | `Identity`, display names, descriptions, `Application Id`, `Executable`, the startup task id. |
| `Telegram/SourceFiles/platform/win/windows_autostart_task.cpp` | `LumigramStartupTask`, twice. |
| `Telegram/SourceFiles/platform/win/specific_win.cpp` | The "Lumigram UWP" data folder. Keep it as is: a Store copy would lose its data otherwise. |

### Task 5: the build and release workflows

| File | Change |
| --- | --- |
| `.github/workflows/release.yml` | The `github.repository` test accepts both names (decision 1), `Lumigram.exe` in five steps, the tag and the release title (decision 5), comments. |
| `.github/workflows/canary.yml` | `Lumigram.exe` in signing, packing and the portable folder. |
| `.github/workflows/win.yml` | `Lumigram.exe` in the artifact step, two comments. |
| `.github/workflows/upstream-sync.yml` | The sentence that tells the merger which names to keep. |

### Task 6: documents

| File | Change |
| --- | --- |
| `README.md` | 32 mentions: the title, the line "modern UI for Telegram" under it, the installer file name, the picture names. Repository addresses stay until the repository is renamed; they work before and after. The icon table describes the new R. |
| `docs/assets/lumigram-*.png` | Five pictures renamed to `ruho-*.png`; retake any that show the old name or icon. |
| `CODE_SIGNING_POLICY.md` | Seven mentions, file names and the repository address. |
| `docs/building-win.md`, `docs/release-notes/README.md` | Three mentions. |
| `docs/release-notes/next.md` | A new entry, and one with a picture for the new icon: the app is now Ruho, it installs over Lumigram, pins have to be made again. |
| `AGENTS.md`, `.agents/shared/test-loop.md`, `.agents/skills/perform-task/references/pipeline.md` | `out/Debug/Lumigram.exe`, seven mentions. This commit takes the `[ai]` prefix and is separate. |
| `docs/ui-modernization/README.md`, `checks/README.md`, `windows-runbook.md`, `tools/Ui-Checks.Common.ps1` | The living documents and the check script, which looks for `Lumigram.exe`. |

Dated plans, check records and reference sheets in this directory keep the
name they were written with.

### Icons

A separate session draws them: options for the main icon first, then the 19
other icons, the tray icon, the Store pictures and the letter on the branded
screens with the R. `Telegram/build/app_icons.ps1` has one temporary folder
name with "lumigram" in it; it changes with the icons.

### Outside the repository, for the user

- Rename the repository (decision 1), then update the `origin` address here.
- SignPath: the project and the signed file names are registered as Lumigram.
- The Telegram API application's title on my.telegram.org.
- Partner Center, if the Store package is used (decision 3).
- The repository description and topics on GitHub.

## Stays as it is

- `AppId`, the installer's GUID: it is what makes the upgrade land on the
  existing install.
- Upstream's own names: the `Telegram` build target, `Telegram.rc`,
  `TelegramWidgetHelper.exe`, `tdata`, `tg://`, `.telegramcrash`, and the
  macOS and Linux names.
- The `lib_ui` fork's repository name and the old release tags.

## Checks

1. A Debug build produces `out\Debug\Ruho.exe` and starts.
2. A search for "Lumigram" over tracked files finds only: the
   `[InstallDelete]` lines, the "Lumigram UWP" folder, and dated documents.
3. Install the new installer over an installed Lumigram beta: still signed
   in, one program file, Start menu and desktop shortcuts say Ruho, autostart
   still on, "Apps" in Windows Settings lists one entry named Ruho.
4. Install on a profile without Lumigram: the folder is `%APPDATA%\Ruho`.
5. The window title, tray menu, a notification, the start screen and the
   About box say Ruho, as in the [mockup](../polish-references/app-name/ruho.png).

## Checked on 2027-01-02

- The Debug build produces `out\Debug\Ruho.exe`; its file properties say Ruho
  and "Ruho contributors". The speech file was held at the installed
  library's calls for the build, as in earlier local builds.
- Started on an empty profile folder, the window title is "Ruho" and the
  start screen says so, with the new icon after a second build.

  ![The start screen of the Debug build](../checks/images/rename-ruho/start.png)

- `setup.iss` compiles with Inno Setup 6 against stand-in files.
- Not checked: installing over an installed Lumigram (checks 3 and 4), which
  needs a Release build and the user's installed copy.
