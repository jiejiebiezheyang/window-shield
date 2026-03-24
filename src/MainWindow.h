/**
 * @file MainWindow.h
 * @brief 主窗口头文件 - 定义主窗口类
 *
 * 主窗口包含一个带复选框的 ListView 控件，用于显示和管理系统中的所有可见窗口。
 */

#pragma once

#include <windows.h>
#include <unordered_map>
#include "WindowHandler.h"

 /**
  * @class MainWindow
  * @brief 应用程序主窗口类
  *
  * 功能：
  * - 显示系统中所有可见窗口的列表
  * - 通过复选框控制窗口的 Display Affinity 状态
  * - 定时同步窗口列表和状态
  */
class MainWindow
{
public:
    MainWindow();
    ~MainWindow();

    /**
     * @brief 创建主窗口
     * @param hInstance 应用程序实例句柄
     * @return 成功返回 true，失败返回 false
     */
    bool Create(HINSTANCE hInstance);

    /**
     * @brief 运行消息循环
     * @return 应用程序退出码
     */
    int Run();

private:
    HWND m_hWnd;                    ///< 主窗口句柄
    HWND m_hListView;               ///< ListView 控件句柄
    HINSTANCE m_hInstance;          ///< 应用程序实例句柄
    bool m_flagToPreserveSettings;  ///< 是否保留用户设置（首次加载后设为 true）
    std::unordered_map<HWND, WindowInfo> m_windowMap;  ///< 窗口句柄到窗口信息的映射

    /**
     * @brief 窗口过程函数（静态）
     * @param hWnd 窗口句柄
     * @param message 消息 ID
     * @param wParam 消息参数
     * @param lParam 消息参数
     * @return 消息处理结果
     */
    static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

    /**
     * @brief 处理 WM_CREATE 消息
     *
     * 创建 ListView 控件并初始化定时器
     */
    void OnCreate();

    /**
     * @brief 处理 WM_TIMER 消息
     *
     * 定时同步窗口列表和状态
     */
    void OnTimer();

    /**
     * @brief 处理 WM_SIZE 消息
     *
     * 调整 ListView 控件大小以填充整个客户区
     */
    void OnSize();

    /**
     * @brief 同步窗口列表
     *
     * 检测新窗口、更新已关闭窗口、更新窗口标题
     */
    void SyncWindowList();

    /**
     * @brief 更新复选框状态
     *
     * 读取每个窗口的 Display Affinity 状态并更新复选框，
     * 同时响应用户的复选框操作。
     */
    void UpdateCheckStates();

    /**
     * @brief 处理 ListView 通知消息
     * @param pnmh 通知消息头指针
     */
    void OnListViewNotify(LPNMHDR pnmh);

    /**
     * @brief 从窗口句柄获取 MainWindow 对象指针
     * @param hWnd 窗口句柄
     * @return MainWindow 对象指针
     */
    static MainWindow* GetThisFromHWND(HWND hWnd);
};
