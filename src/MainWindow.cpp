/**
 * @file MainWindow.cpp
 * @brief 主窗口实现文件
 *
 * 实现了主窗口的创建、消息处理和窗口列表管理功能。
 */

#include "MainWindow.h"
#include <commctrl.h>
#include "resource.h"

#define ID_TIMER 1       ///< 定时器 ID
#define ID_LISTVIEW 100  ///< ListView 控件 ID

static const WCHAR* CLASS_NAME = L"WindowShieldClass";    ///< 窗口类名
static const WCHAR* REGISTRY_KEY = L"Software\\WindowShield";  ///< 注册表键路径

/**
 * @brief 构造函数
 *
 * 初始化所有成员变量为默认值
 */
MainWindow::MainWindow()
    : m_hWnd(nullptr)
    , m_hListView(nullptr)
    , m_hInstance(nullptr)
    , m_flagToPreserveSettings(false)
    , m_savedStatesApplied(false)
{
}

/**
 * @brief 析构函数
 */
MainWindow::~MainWindow()
{
}

/**
 * @brief 从窗口句柄获取 MainWindow 对象指针
 * @param hWnd 窗口句柄
 * @return MainWindow 对象指针
 *
 * 通过 GWLP_USERDATA 存储和获取 this 指针
 */
MainWindow* MainWindow::GetThisFromHWND(HWND hWnd)
{
    return reinterpret_cast<MainWindow*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
}

/**
 * @brief 创建主窗口
 * @param hInstance 应用程序实例句柄
 * @return 成功返回 true，失败返回 false
 *
 * 步骤：
 * 1. 初始化通用控件
 * 2. 注册窗口类
 * 3. 创建窗口
 */
bool MainWindow::Create(HINSTANCE hInstance)
{
    m_hInstance = hInstance;

    // 初始化 ListView 控件类
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icex);

    // 注册窗口类
    WNDCLASSEXW wcex = { 0 };
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wcex.lpszClassName = CLASS_NAME;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1));
    wcex.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1));

    RegisterClassExW(&wcex);

    // 创建主窗口
    // 注意：将 this 指针作为 lpParam 传递，在 WM_CREATE 中获取
    m_hWnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"WindowShield",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        340, 450,
        nullptr,
        nullptr,
        hInstance,
        this
    );

    if (m_hWnd == nullptr)
    {
        return false;
    }

    // 设置软件本身隐藏
    SetWindowDisplayAffinity(m_hWnd, WDA_EXCLUDEFROMCAPTURE);

    return true;
}

/**
 * @brief 运行消息循环
 * @return 应用程序退出码
 */
int MainWindow::Run()
{
    ShowWindow(m_hWnd, SW_SHOW);
    UpdateWindow(m_hWnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}

/**
 * @brief 窗口过程函数
 * @param hWnd 窗口句柄
 * @param message 消息 ID
 * @param wParam 消息参数
 * @param lParam 消息参数
 * @return 消息处理结果
 *
 * 处理的消息：
 * - WM_CREATE: 初始化窗口
 * - WM_TIMER: 定时同步窗口列表
 * - WM_SIZE: 窗口大小改变
 * - WM_NOTIFY: ListView 通知
 * - WM_DESTROY: 退出程序
 */
LRESULT CALLBACK MainWindow::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    MainWindow* pThis = nullptr;

    if (message == WM_CREATE)
    {
        // 从 CREATESTRUCT 中获取 this 指针并存储到 GWLP_USERDATA
        LPCREATESTRUCT pcs = reinterpret_cast<LPCREATESTRUCT>(lParam);
        pThis = reinterpret_cast<MainWindow*>(pcs->lpCreateParams);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
        pThis->m_hWnd = hWnd;
        pThis->OnCreate();
    }
    else
    {
        pThis = GetThisFromHWND(hWnd);
    }

    if (pThis)
    {
        switch (message)
        {
        case WM_TIMER:
            pThis->OnTimer();
            return 0;

        case WM_NOTIFY:
            if (reinterpret_cast<LPNMHDR>(lParam)->idFrom == ID_LISTVIEW)
            {
                pThis->OnListViewNotify(reinterpret_cast<LPNMHDR>(lParam));
            }
            break;

        case WM_SIZE:
            pThis->OnSize();
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }
    }

    return DefWindowProcW(hWnd, message, wParam, lParam);
}

/**
 * @brief 处理 WM_CREATE 消息
 *
 * 创建 ListView 控件：
 * - 设置 LVS_REPORT 样式（报表视图）
 * - 设置 LVS_EX_CHECKBOXES 扩展样式（复选框）
 * - 设置 LVS_EX_FULLROWSELECT 扩展样式（整行选中）
 * - 添加列标题
 * - 启动定时器（500ms）
 */
void MainWindow::OnCreate()
{
    // 创建 ListView 控件
    // LVS_NOCOLUMNHEADER: 隐藏列标题
    m_hListView = CreateWindowExW(
        0,
        WC_LISTVIEWW,
        L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | LVS_REPORT | LVS_SINGLESEL | LVS_NOCOLUMNHEADER,
        0, 0,
        324, 412,
        m_hWnd,
        reinterpret_cast<HMENU>(ID_LISTVIEW),
        m_hInstance,
        nullptr
    );

    // 设置扩展样式：复选框 + 整行选中
    ListView_SetExtendedListViewStyle(m_hListView, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);

    // 添加列
    LVCOLUMNW lvc = { 0 };
    lvc.mask = LVCF_WIDTH | LVCF_TEXT;
    lvc.cx = 300;
    lvc.pszText = const_cast<LPWSTR>(L"Window Title");
    ListView_InsertColumn(m_hListView, 0, &lvc);

    // 启动定时器（每 500ms 触发一次）
    SetTimer(m_hWnd, ID_TIMER, 500, nullptr);

    // 初始调整列宽
    ListView_SetColumnWidth(m_hListView, 0, LVSCW_AUTOSIZE_USEHEADER);
}

/**
 * @brief 处理 WM_TIMER 消息
 *
 * 定时执行：
 * 1. 同步窗口列表（检测新窗口/已关闭窗口）
 * 2. 更新复选框状态（读取实际状态，响应用户操作）
 * 3. 首次同步后，应用保存的窗口状态
 */
void MainWindow::OnTimer()
{
    SyncWindowList();
    UpdateCheckStates();

    if (!m_savedStatesApplied)
    {
        ApplySavedWindowStates();
        m_savedStatesApplied = true;
    }
}

/**
 * @brief 获取窗口的进程可执行文件名
 * @param hWnd 目标窗口句柄
 * @return 进程可执行文件名（如 "notepad.exe"），失败返回空字符串
 *
 * 通过窗口句柄获取所属进程 ID，打开进程后查询可执行文件路径，
 * 提取文件名部分作为跨会话稳定的窗口标识。
 */
std::wstring MainWindow::GetWindowIdentifier(HWND hWnd)
{
    DWORD procId = 0;
    GetWindowThreadProcessId(hWnd, &procId);

    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, procId);
    if (hProcess == nullptr)
    {
        return L"";
    }

    WCHAR exePath[MAX_PATH];
    DWORD size = MAX_PATH;
    std::wstring result;

    if (QueryFullProcessImageNameW(hProcess, 0, exePath, &size))
    {
        std::wstring path(exePath, size);
        size_t pos = path.find_last_of(L"\\/");
        result = (pos != std::wstring::npos) ? path.substr(pos + 1) : path;
    }

    CloseHandle(hProcess);
    return result;
}

/**
 * @brief 保存窗口状态到注册表
 * @param hWnd 目标窗口句柄
 * @param affinity Display Affinity 值
 *
 * 以进程可执行文件名作为注册表值名称，保存窗口的隐藏状态。
 * affinity > 0 时写入注册表，affinity == 0 时删除对应注册表项。
 */
void MainWindow::SaveWindowState(HWND hWnd, int affinity)
{
    std::wstring identifier = GetWindowIdentifier(hWnd);
    if (identifier.empty())
    {
        return;
    }

    HKEY hKey;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, REGISTRY_KEY, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &hKey, nullptr) == ERROR_SUCCESS)
    {
        if (affinity > 0)
        {
            RegSetValueExW(hKey, identifier.c_str(), 0, REG_DWORD, reinterpret_cast<const BYTE*>(&affinity), sizeof(affinity));
        }
        else
        {
            RegDeleteValueW(hKey, identifier.c_str());
        }
        RegCloseKey(hKey);
    }
}

/**
 * @brief 应用保存的窗口状态
 *
 * 从注册表读取之前保存的窗口隐藏状态，对匹配的窗口：
 * 1. 设置复选框为勾选状态
 * 2. 调用 SetWindowDisplayAffinity 隐藏窗口
 *
 * 仅在首次定时器同步后调用一次，避免与正常同步逻辑冲突。
 */
void MainWindow::ApplySavedWindowStates()
{
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, REGISTRY_KEY, 0, KEY_READ, &hKey) != ERROR_SUCCESS)
    {
        return;
    }

    int count = ListView_GetItemCount(m_hListView);
    for (int i = 0; i < count; i++)
    {
        LVITEMW lvi = { 0 };
        lvi.mask = LVIF_PARAM;
        lvi.iItem = i;
        ListView_GetItem(m_hListView, &lvi);
        HWND handle = reinterpret_cast<HWND>(lvi.lParam);

        std::wstring identifier = GetWindowIdentifier(handle);
        if (identifier.empty())
        {
            continue;
        }

        DWORD affinity = 0;
        DWORD dataSize = sizeof(affinity);
        if (RegQueryValueExW(hKey, identifier.c_str(), nullptr, nullptr, reinterpret_cast<LPBYTE>(&affinity), &dataSize) == ERROR_SUCCESS)
        {
            if (affinity > 0)
            {
                ListView_SetCheckState(m_hListView, i, TRUE);
                WindowHandler::SetWindowDisplayAffinity(handle, 0x11);
            }
        }
    }

    RegCloseKey(hKey);
}

/**
 * @brief 处理 WM_SIZE 消息
 *
 * 调整 ListView 控件大小以填充整个客户区，并调整列宽
 */
void MainWindow::OnSize()
{
    if (m_hListView)
    {
        RECT rc;
        GetClientRect(m_hWnd, &rc);
        MoveWindow(m_hListView, 0, 0, rc.right - rc.left, rc.bottom - rc.top, TRUE);
        // 调整列宽以填充整个 ListView
        ListView_SetColumnWidth(m_hListView, 0, LVSCW_AUTOSIZE_USEHEADER);
    }
}

/**
 * @brief 同步窗口列表
 *
 * 算法：
 * 1. 将所有现有窗口标记为 "不存在"
 * 2. 枚举当前可见窗口，更新或添加窗口信息
 * 3. 移除已关闭的窗口
 *
 * 使用 stillExists 标志来检测已关闭的窗口
 */
void MainWindow::SyncWindowList()
{
    // 步骤 1：将所有现有窗口标记为 "不存在"
    int count = ListView_GetItemCount(m_hListView);
    for (int i = 0; i < count; i++)
    {
        LVITEMW lvi = { 0 };
        lvi.mask = LVIF_PARAM;
        lvi.iItem = i;
        ListView_GetItem(m_hListView, &lvi);
        HWND handle = reinterpret_cast<HWND>(lvi.lParam);
        if (m_windowMap.find(handle) != m_windowMap.end())
        {
            m_windowMap[handle].stillExists = false;
        }
    }

    // 步骤 2：枚举当前可见窗口
    auto windows = WindowHandler::GetVisibleWindows();

    for (const auto& window : windows)
    {
        if (m_windowMap.find(window.handle) != m_windowMap.end())
        {
            // 窗口已存在，更新状态和标题
            m_windowMap[window.handle].stillExists = true;
            m_windowMap[window.handle].title = window.title;

            // 更新 ListView 中的标题
            count = ListView_GetItemCount(m_hListView);
            for (int i = 0; i < count; i++)
            {
                LVITEMW lvi = { 0 };
                lvi.mask = LVIF_PARAM;
                lvi.iItem = i;
                ListView_GetItem(m_hListView, &lvi);
                if (reinterpret_cast<HWND>(lvi.lParam) == window.handle)
                {
                    lvi.mask = LVIF_TEXT;
                    lvi.pszText = const_cast<LPWSTR>(window.title.c_str());
                    ListView_SetItem(m_hListView, &lvi);
                    break;
                }
            }
        }
        else
        {
            // 新窗口，添加到列表
            m_windowMap[window.handle] = window;
            LVITEMW lvi = { 0 };
            lvi.mask = LVIF_TEXT | LVIF_PARAM;
            lvi.iItem = ListView_GetItemCount(m_hListView);
            lvi.pszText = const_cast<LPWSTR>(window.title.c_str());
            lvi.lParam = reinterpret_cast<LPARAM>(window.handle);
            ListView_InsertItem(m_hListView, &lvi);
        }
    }

    // 步骤 3：移除已关闭的窗口
    std::vector<HWND> toRemove;
    for (auto& pair : m_windowMap)
    {
        if (!pair.second.stillExists)
        {
            toRemove.push_back(pair.first);
        }
    }

    for (HWND handle : toRemove)
    {
        int itemCount = ListView_GetItemCount(m_hListView);
        for (int i = 0; i < itemCount; i++)
        {
            LVITEMW lvi = { 0 };
            lvi.mask = LVIF_PARAM;
            lvi.iItem = i;
            ListView_GetItem(m_hListView, &lvi);
            if (reinterpret_cast<HWND>(lvi.lParam) == handle)
            {
                ListView_DeleteItem(m_hListView, i);
                break;
            }
        }
        m_windowMap.erase(handle);
    }
}

/**
 * @brief 更新复选框状态
 *
 * 逻辑：
 * 1. 读取每个窗口的实际 Display Affinity 状态
 * 2. 如果用户更改了复选框，调用 SetWindowDisplayAffinity
 * 3. 同步复选框状态与实际状态
 *
 * flagToPreserveSettings 标志：
 * - 首次加载时为 false，不响应用户操作
 * - 之后为 true，响应用户操作
 */
void MainWindow::UpdateCheckStates()
{
    int count = ListView_GetItemCount(m_hListView);
    for (int i = 0; i < count; i++)
    {
        // 获取窗口句柄
        LVITEMW lvi = { 0 };
        lvi.mask = LVIF_PARAM;
        lvi.iItem = i;
        ListView_GetItem(m_hListView, &lvi);
        HWND handle = reinterpret_cast<HWND>(lvi.lParam);

        // 读取实际状态
        int status = WindowHandler::GetWindowDisplayAffinity(handle);
        bool isProtected = status > 0;

        // 获取复选框状态
        BOOL checked = ListView_GetCheckState(m_hListView, i);

        // 如果用户更改了复选框，应用更改
        if (m_flagToPreserveSettings)
        {
            bool target = checked != FALSE;
            if (target != isProtected)
            {
                // 调用跨进程注入设置 Display Affinity
                WindowHandler::SetWindowDisplayAffinity(handle, target ? 0x11 : 0x0);
                status = WindowHandler::GetWindowDisplayAffinity(handle);
                isProtected = status > 0;
                // 保存窗口状态到注册表
                SaveWindowState(handle, target ? 0x11 : 0x0);
            }
        }

        // 同步复选框状态
        if ((isProtected && !checked) || (!isProtected && checked))
        {
            ListView_SetCheckState(m_hListView, i, isProtected ? TRUE : FALSE);
        }
    }

    // 首次加载完成后，启用用户设置保留
    m_flagToPreserveSettings = true;
}

/**
 * @brief 处理 ListView 通知消息
 * @param pnmh 通知消息头指针
 *
 * 当前未使用，保留用于扩展（如即时响应复选框点击）
 */
void MainWindow::OnListViewNotify(LPNMHDR pnmh)
{
    (void)pnmh;  // 未使用参数
}
