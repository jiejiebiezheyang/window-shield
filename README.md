# WindowShield

一个轻量级的 Windows 桌面应用程序，用于控制窗口是否被屏幕共享/录屏软件捕获。

通俗点讲，就是你在使用屏幕共享软件（如 Zoom、Teams、OBS 等）时，有些窗口你不希望被共享，比如游戏窗口、聊天窗口等。这个应用程序可以帮助你实现这个功能。

## 功能特性

- 显示系统中所有可见窗口的列表
- 通过复选框一键控制窗口的捕获保护状态
- 支持跨进程控制任意窗口
- 同时支持 x86 和 x64 目标进程
- 实时同步窗口状态

## 使用方法

1. 运行程序后，列表中会显示所有可见窗口
2. 勾选窗口前的复选框，该窗口将被隐藏，不会被屏幕共享/录屏捕获
3. 取消勾选，窗口恢复正常显示

## 技术原理

### Display Affinity

程序使用 Windows 的 `SetWindowDisplayAffinity` API 来控制窗口的捕获行为：

- `WDA_EXCLUDEFROMCAPTURE` (0x11)：窗口被排除在捕获之外
- `0`：窗口正常显示，可被捕获

### 跨进程注入

由于 `SetWindowDisplayAffinity` 只能控制当前进程的窗口，本程序通过以下技术实现跨进程控制：

1. 获取目标窗口所属进程 ID
2. 打开目标进程并检测架构（x86/x64）
3. 解析目标进程中 user32.dll 的 PE 导出表，定位 `SetWindowDisplayAffinity` 函数地址
4. 生成对应的 shellcode（x86/x64）
5. 在目标进程中分配内存并写入 shellcode
6. 使用 `CreateRemoteThread` 创建远程线程执行 shellcode

## ⚠️ 关于杀毒软件误报

由于程序使用了跨进程注入技术，可能会被部分杀毒软件误报。

**解决方法：**

- 将程序添加到杀毒软件的白名单/排除列表中
- Windows Defender：设置 → 更新和安全 → Windows 安全中心 → 病毒和威胁防护 → 管理设置 → 排除项 → 添加排除项

**程序源代码完全开放，可自行编译验证安全性。**

## 构建要求

- CMake 3.15+
- Visual Studio 2019+ 或其他支持 C++17 的编译器
- Windows SDK

## 构建

```bash
cmake -B build
cmake --build build --config Release
```

## 项目结构

```
window-sharing-hider/
├── src/
│   ├── main.cpp           # 应用程序入口
│   ├── MainWindow.h       # 主窗口类定义
│   ├── MainWindow.cpp     # 主窗口实现（GUI 和窗口列表管理）
│   ├── WindowHandler.h    # 窗口处理器类定义
│   └── WindowHandler.cpp  # 窗口处理器实现（跨进程注入核心逻辑）
├── CMakeLists.txt         # CMake 构建配置
└── README.md
```

## 依赖库

- user32
- dwmapi
- psapi
- kernel32
- comctl32

## 注意事项

- 程序可能需要管理员权限才能控制其他进程的窗口
- 部分受保护的系统窗口可能无法被控制
- 程序窗口自身默认启用捕获保护

## License

MIT License
