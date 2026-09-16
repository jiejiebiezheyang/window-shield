/**
 * @file Updater.cpp
 * @brief 更新器
 *
 * 用于检查更新程序
 */
 //#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <iostream>
#include <windows.h>
#include <winhttp.h>
#include <shellapi.h>
#include <cstdio>

#include "nlohmann/json.hpp"
#include "Updater.h"

using json = nlohmann::json;

/**
 * @brief 启动时检查更新
 */
void updateOnStartUp()
{
    try
    {
        // 1. 打开会话
        HINTERNET hSession = WinHttpOpen(
            L"VersionChecker/1.0",
            WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
            WINHTTP_NO_PROXY_NAME,
            WINHTTP_NO_PROXY_BYPASS,
            0);
        if (!hSession) return;
        // 2. 连接服务器
        HINTERNET hConnect = WinHttpConnect(
            hSession,
            L"api.gitee.com",
            INTERNET_DEFAULT_HTTPS_PORT,   // 443
            0);
        if (!hConnect) return;
        // 3. 创建请求（路径 + HTTPS + 自动跟随重定向）
        HINTERNET hRequest = WinHttpOpenRequest(
            hConnect,
            L"GET",
            L"/api/v5/repos/jiejiebiezheyang/window-shield/releases/latest",
            NULL,
            WINHTTP_NO_REFERER,
            WINHTTP_DEFAULT_ACCEPT_TYPES,
            WINHTTP_FLAG_SECURE | WINHTTP_FLAG_REFRESH);  // 关键
        if (!hRequest) return;
        // 4. 发送请求
        if (!WinHttpSendRequest(
            hRequest,
            WINHTTP_NO_ADDITIONAL_HEADERS, 0,
            WINHTTP_NO_REQUEST_DATA, 0,
            0, 0))
        {

            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
        }
        // 5. 接收响应
        if (!WinHttpReceiveResponse(hRequest, NULL))
        {

            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
        }
        // 6. 读取响应体到 std::string
        std::string response;
        {
            DWORD dwSize = 0;
            DWORD dwDownloaded = 0;
            do
            {
                if (!WinHttpQueryDataAvailable(hRequest, &dwSize))
                {
                    printf("WinHttpQueryDataAvailable failed: %lu\n", GetLastError());
                    break;
                }
                if (dwSize == 0) break;   // 读完了

                // 用 std::string 当缓冲区，避免手动 new/delete
                std::string chunk(dwSize, '\0');

                if (!WinHttpReadData(hRequest, &chunk[0], dwSize, &dwDownloaded))
                {
                    printf("WinHttpReadData failed: %lu\n", GetLastError());
                    break;
                }

                chunk.resize(dwDownloaded);   // 按实际读取长度裁剪
                response += chunk;            // 追加
            } while (dwSize > 0);
        }

        json body_json = json::parse(response);
        int release_id = body_json["id"]; // 尝试获取 release_id
        if (!body_json.contains("id")) return;
        std::string tag_name = body_json["tag_name"]; // 获取 tag_name
        if (HasNewVersion(tag_name))
        {
            std::string info = "检测到新版本 " + tag_name + " , 是否立即前往下载";
            std::wstring w_info = StringToWString(info);
            int result = MessageBoxExW(nullptr, w_info.c_str(), L"更新提示", MB_OKCANCEL | MB_ICONINFORMATION, 0);
            if (result == IDOK)
            {
                //  打开浏览器
                OpenUrl(tag_name);
            }
        }
    }
    catch (const std::exception& e) {}
}

/**
 * @brief UTF-8字符串转换为宽字符
 * @param str UTF-8字符串
 * @param codePage 编码页
 * @return 宽字符串
 */
std::wstring StringToWString(const std::string& str, UINT codePage)
{
    if (str.empty()) return std::wstring();
    int size = MultiByteToWideChar(codePage, 0, str.c_str(), (int)str.size(), nullptr, 0);
    std::wstring result(size, 0);
    MultiByteToWideChar(codePage, 0, str.c_str(), (int)str.size(), &result[0], size);
    return result;
}

/**
 * @brief 宽字符转换为UTF-8字符串
 * @param wstr 宽字符串
 * @param codePage 编码页
 * @return UTF-8字符串
 */
std::string WStringToString(const std::wstring& wstr, UINT codePage)
{
    if (wstr.empty()) return "";
    int size = WideCharToMultiByte(codePage, 0, wstr.c_str(), (int)wstr.size(),
        nullptr, 0, nullptr, nullptr);
    std::string result(size, 0);
    WideCharToMultiByte(codePage, 0, wstr.c_str(), (int)wstr.size(),
        &result[0], size, nullptr, nullptr);
    return result;
}

/**
 * @brief 打开新版本url
 * @param tag_name 版本标签名称
 * @return 是否成功打开url
 */
bool OpenUrl(const std::string& tag_name)
{
    std::string release_url = "https://gitee.com/jiejiebiezheyang/window-shield/releases/tag/" + tag_name;
    std::wstring wUrl = StringToWString(release_url);
    HINSTANCE h = ShellExecuteW(
        nullptr, L"open", wUrl.c_str(), nullptr, nullptr, SW_SHOWNORMAL);

    // 返回值 > 32 表示成功
    return reinterpret_cast<INT_PTR>(h) > 32;
}

/**
 * @brief 根据版本标签判断是否有新版本
 * @param remote_tag 远程版本标签
 * @return 是否有新版本
 */
bool HasNewVersion(const std::string& remote_tag)
{
    // 解析远程版本号
    std::string s = remote_tag;
    if (!s.empty() && (s[0] == 'v' || s[0] == 'V'))
        s = s.substr(1);
    if (auto pos = s.find_first_not_of("0123456789.");
        pos != std::string::npos)
        s = s.substr(0, pos);

    int r_major = 0, r_minor = 0, r_patch = 0;
    sscanf_s(s.c_str(), "%d.%d.%d", &r_major, &r_minor, &r_patch);
    // 逐段比较
    if (r_major != APP_VERSION_MAJOR) return r_major > APP_VERSION_MAJOR;
    if (r_minor != APP_VERSION_MINOR) return r_minor > APP_VERSION_MINOR;
    if (r_patch != APP_VERSION_PATCH) return r_patch > APP_VERSION_PATCH;
    return false;
}