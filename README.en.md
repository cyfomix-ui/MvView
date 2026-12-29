# MvView v0.44

[日本語](README.md)

![MvView previewing Explorer media](docs/images/MvView_Title.png)

MvView is a resident C++/Win32 application that previews images, videos, and audio in a small libmpv-powered window when you hover over media items in Windows 11 Explorer.

## v0.41 (2026-11-20)

- Clicking outside the preview closes it. In click mode, left-clicking another media item opens that item's preview.
- Settings now lets you set the multi-selection playback confirmation delay from 0 to 5 seconds. The default is 1.5 seconds. In click mode, the delay runs from the last selection click release. In hover mode, it runs from the start of the hover wait over a selected item.
- The Release x64 build passed with zero compiler warnings or errors, all 58 unit checks passed, and the EXE file and product versions matched 0.41. Interactive clicks, dialog timing, and EXE startup remain unverified.

## v0.40 (2026-11-18)

- Replaces clipboard notices with a non-activating owned popup Tips; never falls back to a modal dialog.
- Places a roughly 128px thumbnail (scaled for DPI) and copy message above the current progress position; dismisses after 1.5 seconds.
- Captures asynchronously without changing playback state. Routes preview clicks explicitly to avoid duplicate native-video pause handling.
- Discards stale capture replies after media changes or close.
- Validation: Release x64 build passed with zero warnings/errors; 53 unit checks passed including actual hidden preview/owned Tips creation, no-activate style, click classification, and progress-relative placement; EXE version 0.40 verified. Asynchronous real-media capture, playback continuity, and Tips appearance remain untested.

## v0.39 (2026-11-18)

- Double-click the video/image area to copy the current frame to the clipboard as CF_DIB, excluding controls and notices.
- Shows the captured thumbnail above the playback bar with a translucent copied-message band for about three seconds; clears it on media changes and close.
- Reports capture/copy failures. Single-click pause/resume waits for double-click detection, so copying does not toggle playback.
- Captures via libmpv `screenshot-raw video` in memory without saving an image file.
- Validation: Release x64 build passed with zero warnings/errors; 43 unit checks passed including screenshot decoding, row padding, DIB orientation, and malformed data rejection; EXE version 0.39 verified. Actual media capture/paste, click interactions, and notification appearance remain untested.

## v0.38 (2026-11-18)

- Adds 1080p, 1280p, and 1600p preview sizes to settings, saved configuration, and wheel adjustment.
- Scales oversized preview windows to fit the monitor work area. This controls display size and does not improve source-media quality.
- Validation: Release x64 build passed with zero warnings/errors; 32 unit checks passed, including resolution limits/steps, accepted settings values, and monitor bounds; EXE version 0.38 verified. Interactive appearance remains untested.

## v0.37 (2026-11-18)

- Mouse Back (XBUTTON1) / Forward (XBUTTON2) switches exactly one media item per click on release; ignores repeated down notifications while held.
- Keeps wheel tilt behavior. Captures the complete button gesture in the preview/source context to prevent simultaneous Explorer folder navigation.
- Fixes the missing Advapi32 dependency in the standalone test build.
- Validation: Release x64 build passed with zero warnings/errors; 14 existing navigation/wheel unit checks passed; EXE version 0.37 verified. Physical Back/Forward and tilt input remain untested.

## v0.36 (2026-11-18)

- Use Left/Right keys or horizontal wheel tilt to browse media in the same frame, updating its filename header; stops at either end.
- Uses Explorer view order and follows selection for a single preview when available. Direct/external opens use natural filename order in the same folder.
- Wheel changes 180/240/360/480/720p without restarting playback; Ctrl+wheel seeks five seconds. Volume popup keeps its volume-wheel control.
- Right-click the preview to close all frames. With multiple previews, navigation targets the frame under the pointer, otherwise the first frame.
- Arrow interception is limited to the source/preview foreground, excludes text editing and modified keys. Tilt requires a driver that emits Windows horizontal wheel events.
- Validation: Release x64 build passed with zero warnings/errors; EXE version 0.36 verified. Added unit tests could not run because their standalone link configuration lacks Advapi32 registry APIs; stopped after two fixes. Interactive input, tilt hardware, selection following, and playback continuity remain untested.

## v0.35 (2026-11-18)

- Show a dialog with required x64 libmpv DLL names, installation folder, and acquisition instructions instead of a black preview when initialization fails.
- Suppress repeated notices across tiles/hover retries; retry after installing DLLs. Saving settings or successful initialization resets the notice.
- Validation: Release x64 build passed with zero warnings/errors; EXE version 0.35 verified. Interactive missing-DLL dialog and playback checks remain untested.

## v0.34 (2026-11-18)

- Left-click media to preview when hover preview is disabled; retains multi-selection confirmation.
- Publish to the fixed `publish\MvView.exe` path without versioned executable copies.
- Validation: Release x64 build passed with zero warnings/errors; EXE version 0.34 verified. Interactive click/playback checks remain untested. Requires an existing libmpv installation.

## What's new in v0.33

- Unified the task-tray context menu with the Yu Gothic UI 12pt dark menu theme.
- Added the `MvView Ver 0.33` title at the top of the menu.

## What's new in v0.32

- Adds a **Preview position** setting
- Lets you choose **Top-left**, **Top-right**, **Center**, **Bottom-left**, or **Bottom-right**
- Applies the selected position to both single previews and multi-preview tile grids of up to nine items
- Positions previews within the work area of the monitor containing the hovered media item
- Existing settings default to **Top-right**, which is closest to the previous behavior

## Highlights

- Monitors media-item hover only while Explorer is in the foreground
- Resolves full paths safely by cross-checking UI Automation with the active Shell View
- Previews images, video, and audio through libmpv
- Confirms Ctrl/Shift multi-selection before showing up to nine tiled previews
- Configurable hover delay, leave behavior, audio, resolution, border color, preview position, and pointer movement over the preview
- Supports `--open` and generation-aware UTF-16 JSON `WM_COPYDATA` hover IPC
- Notifies you when a newer GitHub Release is available

## Supported media

| Type | Extensions |
|---|---|
| Images | `.jpg` `.jpeg` `.png` `.webp` `.bmp` `.gif` `.tif` `.tiff` |
| Video | `.mp4` `.mkv` `.mov` `.avi` `.webm` `.m4v` `.wmv` `.flv` `.ts` `.mts` `.m2ts` `.mpg` `.mpeg` |
| Audio | `.mp3` `.wav` `.flac` `.m4a` `.aac` `.ogg` `.opus` `.wma` `.aiff` |

## Usage

1. Download and extract the ZIP from Releases.
2. Start `MvView.exe`.
3. Hover over a media item in Explorer for the configured delay.
4. Move away to close the preview, or enable pointer movement onto the preview in Settings.

When hover preview is disabled, left-click a media item in Explorer to preview it. Moving the pointer keeps it open. Clicking outside the preview, changing the selection, switching tabs, or pressing Esc closes it. MvView also refuses to play an item when it cannot resolve its path unambiguously.

## Preview controls

- Click: pause / resume after double-click detection
- Double-click the image area: copy the current frame to the clipboard
- Mouse Back / Forward: one previous / next media item per click
- Left/right keys browse media. Tilt left/right to seek back/forward 10 seconds in videos or browse other media.
- Scroll to resize the preview temporarily. Hold Shift or open the volume slider to adjust volume by 5 points per step. Volume adjustments unmute that preview and show its volume for 1.5 seconds.
- Click or drag the timeline to seek. In click mode, hold a single Explorer media file for 650 ms and release to rename.
- Right-click: close previews
- Click the volume display: open the vertical volume slider
- Esc: close the preview
- Multiple previews: up to nine

## Settings

Settings are stored in:

```text
%APPDATA%\MvView\settings.json
```

The tray Settings dialog includes hover enablement and delay (0–5000 ms; 1500 ms by default for new settings), immediate close on leave, multi-selection confirmation and its delay (0 to 5 seconds, 1.5 by default), pointer movement over the preview, startup audio, resolution, and border color.

## DirectOpen

Open a media file directly from another application or PowerShell:

```powershell
MvView.exe --open "D:\media\sample.mp4"
```

If MvView is already resident, the second process forwards the path to the existing instance.

## External hover IPC

DirectOpen uses `WM_COPYDATA` with `dwData == 1`. External hover clients use `dwData == 0x4D564831` (`MVH1`) with a null-terminated UTF-16 JSON document.

Protocol `mvview-hover` version `1` supports `hover_open`, `hover_update`, `hover_move`, and `hover_close`. Requests include `source_pid`, `request_id`, and a monotonically increasing `generation`; stale requests are ignored.

## libmpv

Runtime DLLs are searched in this order:

```text
mpv-2.dll beside MvView.exe
libmpv-2.dll beside MvView.exe
runtime\mpv-2.dll
runtime\libmpv-2.dll
mpv-2.dll / libmpv-2.dll on PATH
```

MvView can still start in the tray without the DLL, but playback requires a libmpv runtime. When it is missing, MvView displays a notification and the Settings dialog provides a `Get mpv` guide button, automatic detection, and folder selection.

## Build

Requirements:

- Windows 11
- Visual Studio or Build Tools
- Desktop development with C++
- Windows SDK

## Source and asset backup

Create a ZIP containing the source, project files, image assets, and documentation required to build MvView:

```powershell
.\Backup.ps1
```

The default output is `_oldsource\yyyyMMddHHmmss.zip`. Use `.\Backup.ps1 -IncludeRuntime` to include local libmpv runtime DLLs as well.

```powershell
Set-ExecutionPolicy -Scope Process Bypass -Force
.\build.ps1 -Configuration Release -Publish
```

Output:

```text
bin\x64\Release\MvView.exe
publish\MvView.exe
```

## Update check

After startup, MvView checks the latest release of `cyfomix-ui/MvView` once in the background. It only prompts when that version is newer than `version.xml`. The **Download** button opens the release ZIP, or the release page when no asset is attached. Network failures never block startup and do not display an error dialog.

## Log

```text
%APPDATA%\MvView\logs\MvView.log
```

## Known limitations

- Items whose full path cannot be resolved uniquely from UI Automation and the Shell View are not played.
- Virtual items, unavailable cloud placeholders, and items without filesystem paths are unsupported.
- Changes to Explorer's internal UI may require adjustments for particular view modes.

## Versioning

- Current version: `v0.41`
- `version.xml` is the single source of truth.
- The same version is applied to the tray tooltip, About dialog, splash screen, executable resources, and package name.


## v0.32 changes

- Preview Position is now relative to the mouse cursor instead of the monitor.
- Upper-left, upper-right, center, lower-left, and lower-right describe the preview position around the cursor.
- Center places the cursor at the center of the preview area.
- The result is clamped only when it would extend outside the current monitor work area.
- The behavior applies to both single and multi-preview layouts.


## v0.32 changes

- Restored common helper functions accidentally removed in v0.31.
- Fixed declaration order for file, logging, path, window text, and case-insensitive helper functions.
- Fixed registry path escaping and uninstall subkey construction for libmpv detection.
- Replaced ambiguous HKEY/REGSAM initializer lists with typed `std::array` values.
- Fixed `%APPDATA%\MvView\runtime` string escaping.
- Fixed undefined DPI variables and mixed `LONG`/`int` `std::clamp` calls.

Implementation reference: [libmpv screenshot-raw](https://github.com/mpv-player/mpv/blob/master/DOCS/man/input.rst) / [client API](https://github.com/mpv-player/mpv/blob/master/include/mpv/client.h).
