/**
 * @file main.cpp
 * @brief 应用程序入口点
 *
 * 创建并运行主窗口，实现窗口共享隐藏功能。
 */

#include <thread>
#include "MainWindow.h"
#include "Updater.h"

 /**
  * @brief Windows 应用程序入口点
  * @param hInstance 当前应用程序实例句柄
  * @param hPrevInstance 前一个实例句柄（Win32 中始终为 NULL，保留用于 Win16 兼容）
  * @param lpCmdLine 命令行参数字符串
  * @param nCmdShow 窗口显示方式（如 SW_SHOW, SW_MAXIMIZE 等）
  * @return 应用程序退出码
  *
  * 程序功能：
  * 显示所有可见窗口列表，允许用户通过复选框控制窗口是否被屏幕共享/录屏捕获。
  *
  * 使用方法：
  * 1. 运行程序后，列表中会显示所有可见窗口
  * 2. 勾选窗口前的复选框，该窗口将被隐藏，不会被屏幕共享捕获
  * 3. 取消勾选，窗口恢复正常显示
  */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // 消除未使用参数的编译警告
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    std::thread t(updateOnStartUp);
    t.detach();

    // 创建主窗口
    MainWindow mainWindow;

    if (!mainWindow.Create(hInstance))
    {
        return -1;
    }

    // 运行消息循环
    return mainWindow.Run();
}
