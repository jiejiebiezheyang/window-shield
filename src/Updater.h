/**
 * @file Updater.h
 * @brief 更新器头文件
 *
 * 用于检查更新程序
 */

#pragma once

#include <string>
#include <string_view>
#include <cstdint>

#define APP_VERSION_MAJOR 1
#define APP_VERSION_MINOR 1
#define APP_VERSION_PATCH 0

#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)
#define APP_VERSION_STRING \
    TOSTRING(APP_VERSION_MAJOR) "." \
    TOSTRING(APP_VERSION_MINOR) "." \
    TOSTRING(APP_VERSION_PATCH)


void updateOnStartUp();

/**
 * @brief UTF-8字符串转换为宽字符
 */
std::wstring StringToWString(const std::string& str, UINT codePage = CP_UTF8);

/**
 * @brief 宽字符转换为UTF-8字符串
 */
std::string WStringToString(const std::wstring& wstr, UINT codePage = CP_UTF8);

/**
* @brief 打开新版本url
*/
bool OpenUrl(const std::string& tag_name);

/**
* @brief 根据版本标签判断是否有新版本
*/
bool HasNewVersion(const std::string& remote_tag);