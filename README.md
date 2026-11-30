<div align="center">

# WindowShield

**A lightweight Windows utility that controls whether a window is captured by screen sharing / recording software.**

<a href="README.md">English</a> · <a href="README.zh-CN.md">简体中文</a>

[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](LICENSE)
![Version](https://img.shields.io/badge/Version-1.2.0-brightgreen?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=flat-square&logo=windows&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Build](https://img.shields.io/badge/Build-CMake-064F8C?style=flat-square&logo=cmake&logoColor=white)
[![Stars](https://img.shields.io/github/stars/jiejiebiezheyang/window-shield?style=flat-square&logo=github)](https://github.com/jiejiebiezheyang/window-shield/stargazers)

</div>

---

## Introduction

When you use screen sharing / recording software such as Zoom, Teams or OBS, there are windows you may not want to share — chat windows, private documents or game footage. WindowShield excludes those windows from capture with a single click and keeps your privacy safe.

## Features

- 📋 Enumerate all visible windows on the system and display them in a list
- ✅ Toggle capture protection for a window with a single checkbox
- 🔀 Control any window across process boundaries
- 🧩 Support both x86 and x64 target processes
- 🔄 Sync window state and title in real time
- 💾 Remember protection state per application and restore it when a window reappears (e.g. from the tray) or the app restarts
- 🔎 Check for updates automatically on startup

## Usage

1. Run the program as administrator
2. All visible windows are shown in the list
3. Check the checkbox in front of a window → that window is hidden from screen sharing / recording
4. Uncheck it → the window returns to normal
5. Minimize a window to the tray and open it again → its previous protection state is restored

## How It Works

### Display Affinity

The program calls the Windows [`SetWindowDisplayAffinity`](https://learn.microsoft.com/windows/win32/api/winuser/nf-winuser-setwindowdisplayaffinity) API to control capture behavior:

| Value                             | Meaning                             |
| --------------------------------- | ----------------------------------- |
| `WDA_EXCLUDEFROMCAPTURE` (`0x11`) | The window is excluded from capture |
| `0`                               | The window is normal and capturable |

### Cross-Process Injection

`SetWindowDisplayAffinity` only works on windows of the current process, so cross-process control is implemented in the following steps:

1. Get the process ID that owns the target window
2. Open the target process and detect its architecture (x86 / x64)
3. Parse the PE export table of `user32.dll` in the target process to locate `SetWindowDisplayAffinity`
4. Generate shellcode for the matching architecture (x86 / x64)
5. Allocate memory in the target process and write the shellcode
6. Create a remote thread via `CreateRemoteThread` to execute it

### State Persistence

The protection state is stored in the registry under `HKEY_CURRENT_USER\Software\WindowShield`, identified by the process executable name (e.g. `notepad.exe`). The saved state is re-applied whenever a window of that process appears again — after minimizing to the tray, after the window is recreated, or after the application restarts.

Because the executable name is the identifier, all top-level windows of the same application share one protection state. For example, protecting NetEase Cloud Music also restores protection for its lyrics window; unchecking any one of them clears the saved state for all of them. Window titles are not part of the identifier, so titles that change (e.g. the current song) do not affect restoration.

### Auto Update

On startup the program queries the latest release through the Gitee API and prompts the user to download when a new version is found.

## ⚠️ Antivirus False Positives

Because cross-process injection is used, the program may be flagged by some antivirus products.

**How to resolve:**

- Add the program to your antivirus whitelist / exclusion list
- Windows Defender: Settings → Update & Security → Windows Security → Virus & threat protection → Manage settings → Exclusions → Add an exclusion

> The source code is fully open — you can build it yourself to verify its safety.

## Build Requirements

- Windows 10 / 11
- Visual Studio 2019+ (or another MSVC toolchain supporting C++17)
- CMake 3.15+
- Ninja (used by default in the CMake Presets)

## Build

```bash
cmake --preset x64-release
cmake --build out/build/x64-release
```

The traditional way also works:

```bash
cmake -B build
cmake --build build --config Release
```

## Project Structure

```
window-shield/
├── include/
│   ├── MainWindow.h        # Main window class definition
│   ├── WindowHandler.h     # Window enumeration and cross-process injection core
│   ├── Updater.h           # Update checking
│   ├── Resource.h          # Resource definitions
├── src/
│   ├── main.cpp            # Program entry point
│   ├── MainWindow.cpp      # Main window implementation (GUI and window list)
│   ├── WindowHandler.cpp   # Cross-process injection implementation
│   └── Updater.cpp         # Update checking implementation
├── CMakeLists.txt          # Build configuration
├── CMakePresets.json       # CMake presets
├── version.rc.in           # Version resource template
├── icon.ico                # Application icon
└── LICENSE
```

## Dependencies

- user32 / dwmapi / kernel32
- psapi / advapi32
- comctl32
- Shell32 / WinHTTP

## Notes

- Administrator privileges are required to control windows of other processes
- Some protected system windows may not be controllable
- The program's own window has capture protection enabled by default
- Protection state is keyed by executable name, so every window of the same application shares it

## License

[MIT LICENSE](./LICENSE)
