<div align="center">

# WindowShield

**一个轻量级的 Windows 工具，用于控制窗口是否被屏幕共享 / 录屏软件捕获。**

<a href="README.md">English</a> · <a href="README.zh-CN.md">简体中文</a>

[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](LICENSE)
![Version](https://img.shields.io/badge/Version-1.2.0-brightgreen?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=flat-square&logo=windows&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Build](https://img.shields.io/badge/Build-CMake-064F8C?style=flat-square&logo=cmake&logoColor=white)
[![Stars](https://img.shields.io/github/stars/jiejiebiezheyang/window-shield?style=flat-square&logo=github)](https://github.com/jiejiebiezheyang/window-shield/stargazers)

</div>

---

## 简介

在使用 Zoom、Teams、OBS 等屏幕共享 / 录屏软件时，有些窗口你并不希望被共享——比如聊天窗口、私人文档或游戏画面。WindowShield 可以一键将这些窗口排除在捕获范围之外，保护你的隐私。

## 功能特性

- 📋 枚举系统中所有可见窗口并展示列表
- ✅ 通过复选框一键开启 / 关闭窗口的捕获保护
- 🔀 跨进程控制任意窗口
- 🧩 同时支持 x86 与 x64 目标进程
- 🔄 实时同步窗口状态与标题
- 💾 按应用记忆保护状态，窗口从托盘恢复、被重建或程序重启后自动恢复
- 🔎 启动时自动检查更新

## 使用方法

1. 以管理员身份运行程序
2. 列表中会显示所有可见窗口
3. 勾选窗口前的复选框 → 该窗口将被隐藏，不再被屏幕共享 / 录屏捕获
4. 取消勾选 → 窗口恢复正常显示
5. 最小化到托盘后重新打开窗口 → 之前的保护状态会自动恢复

## 技术原理

### Display Affinity

程序调用 Windows 的 [`SetWindowDisplayAffinity`](https://learn.microsoft.com/windows/win32/api/winuser/nf-winuser-setwindowdisplayaffinity) API 控制窗口的捕获行为：

| 值                                | 含义                   |
| --------------------------------- | ---------------------- |
| `WDA_EXCLUDEFROMCAPTURE` (`0x11`) | 窗口被排除在捕获之外   |
| `0`                               | 窗口正常显示，可被捕获 |

### 跨进程注入

`SetWindowDisplayAffinity` 只能作用于当前进程的窗口，因此程序通过以下步骤实现跨进程控制：

1. 获取目标窗口所属进程 ID
2. 打开目标进程并检测其架构（x86 / x64）
3. 解析目标进程中 `user32.dll` 的 PE 导出表，定位 `SetWindowDisplayAffinity` 函数地址
4. 生成对应架构的 shellcode（x86 / x64）
5. 在目标进程中分配内存并写入 shellcode
6. 通过 `CreateRemoteThread` 创建远程线程执行

### 状态持久化

以进程可执行文件名（如 `notepad.exe`）为标识，将窗口的保护状态保存到注册表 `HKEY_CURRENT_USER\Software\WindowShield`。窗口再次出现时——包括从托盘恢复、窗口被应用重建，或程序重启后——会自动重新应用保存的状态。

由于标识是进程可执行文件名，同一个应用的所有顶层窗口共享同一份保护状态。例如勾选网易云音乐后，它的歌词窗口也会一并恢复保护；取消其中任意一个窗口会清除该应用共享的保存状态。窗口标题不参与标识，因此标题随歌曲等动态变化不会影响恢复。

### 自动更新

启动时通过 Gitee API 查询最新 Release，检测到新版本时提示用户前往下载。

## ⚠️ 杀毒软件误报

由于使用了跨进程注入技术，程序可能被部分杀毒软件误报。

**解决方法：**

- 将程序添加到杀毒软件白名单 / 排除列表
- Windows Defender：设置 → 更新和安全 → Windows 安全中心 → 病毒和威胁防护 → 管理设置 → 排除项 → 添加排除项

> 程序源代码完全开放，可自行编译验证安全性。

## 构建要求

- Windows 10 / 11
- Visual Studio 2019+（或其他支持 C++17 的 MSVC 工具链）
- CMake 3.15+
- Ninja（CMake Presets 默认使用）

## 构建

```bash
cmake --preset x64-release
cmake --build out/build/x64-release
```

也可以使用传统方式：

```bash
cmake -B build
cmake --build build --config Release
```

## 项目结构

```
window-shield/
├── include/
│   ├── MainWindow.h        # 主窗口类定义
│   ├── WindowHandler.h     # 窗口枚举与跨进程注入核心
│   ├── Updater.h           # 更新检查
│   ├── Resource.h          # 资源定义
├── src/
│   ├── main.cpp            # 程序入口
│   ├── MainWindow.cpp      # 主窗口实现（GUI 与窗口列表）
│   ├── WindowHandler.cpp   # 跨进程注入实现
│   └── Updater.cpp         # 更新检查实现
├── CMakeLists.txt          # 构建配置
├── CMakePresets.json       # CMake 预设
├── version.rc.in           # 版本资源模板
├── icon.ico                # 应用图标
└── LICENSE
```

## 依赖

- user32 / dwmapi / kernel32
- psapi / advapi32
- comctl32
- Shell32 / WinHTTP

## 注意事项

- 需要管理员权限才能控制其他进程的窗口
- 部分受保护的系统窗口可能无法被控制
- 程序窗口自身默认启用捕获保护
- 保护状态按进程可执行文件名共享，同一应用的多个窗口会一起恢复

## License

[MIT LICENSE](./LICENSE)
