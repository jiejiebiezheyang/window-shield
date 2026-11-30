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
     * @brief 从注册表读取窗口已保存的 Display Affinity
     * @param hWnd 目标窗口句柄
     * @param affinity 输出参数，保存的 Display Affinity 值
     * @return 注册表中存在该窗口的保存记录时返回 true
     */
    bool LoadSavedWindowState(HWND hWnd, int& affinity);

    /**
     * @brief 初始化新加入列表的窗口复选框状态
     * @param hWnd 目标窗口句柄
     * @param itemIndex 该窗口在 ListView 中的行索引
     *
     * 窗口从托盘恢复、或被应用重建时会以新行加入列表，此时需要：
     * 1. 若注册表中存在该进程的保存状态，则重新应用保护；
     * 2. 若没有保存状态，则以窗口当前的实际状态初始化复选框，
     *    避免把"窗口原本就受保护"误判成用户取消勾选。
     */
    void InitializeItemState(HWND hWnd, int itemIndex);

    /**
     * @brief 保存窗口状态到注册表
     * @param hWnd 目标窗口句柄
     * @param affinity Display Affinity 值
     *
     * 以进程可执行文件名作为标识，将窗口的隐藏状态保存到注册表。
     * affinity > 0 时保存，affinity == 0 时删除对应注册表项。
     */
    void SaveWindowState(HWND hWnd, int affinity);

    /**
     * @brief 获取窗口的进程可执行文件名
     * @param hWnd 目标窗口句柄
     * @return 进程可执行文件名（如 "notepad.exe"），失败返回空字符串
     *
     * 通过窗口句柄获取所属进程，再查询进程的可执行文件名。
     * 用作注册表中的窗口标识，跨会话保持稳定。
     */
    static std::wstring GetWindowIdentifier(HWND hWnd);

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
