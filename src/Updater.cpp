/**
 * @file Updater.cpp
 * @brief 更新器
 *
 * 用于检查更新程序
 */
 //#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <iostream>
#include <charconv>
#include <tuple>
#define WIN32_LEAN_AND_MEAN  
#include <Windows.h>
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "Updater.h"
#include <shellapi.h>
#include "httplib.h"
#include "nlohmann/json.hpp"
#include <cstdio>

using json = nlohmann::json;

void updateOnStartUp()
{
    try
    {
        httplib::Client cli("https://api.gitee.com");
        httplib::Result res = cli.Get("/api/v5/repos/jiejiebiezheyang/window-shield/releases/latest");

        if (res)
        {
            // 解析响应体
            std::string body = res->body;
            json body_json = json::parse(body);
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
    }
    catch (const std::exception& e) {}

}

// char (UTF-8) -> wchar_t
std::wstring StringToWString(const std::string& str, UINT codePage)
{
    if (str.empty()) return std::wstring();
    int size = MultiByteToWideChar(codePage, 0, str.c_str(), (int)str.size(), nullptr, 0);
    std::wstring result(size, 0);
    MultiByteToWideChar(codePage, 0, str.c_str(), (int)str.size(), &result[0], size);
    return result;
}

// wchar_t -> char (UTF-8)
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

bool OpenUrl(const std::string& tag_name)
{
    std::string release_url = "https://gitee.com/jiejiebiezheyang/window-shield/releases/tag/" + tag_name;
    std::wstring wUrl = StringToWString(release_url);
    HINSTANCE h = ShellExecuteW(
        nullptr, L"open", wUrl.c_str(), nullptr, nullptr, SW_SHOWNORMAL);

    // 返回值 > 32 表示成功
    return reinterpret_cast<INT_PTR>(h) > 32;
}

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