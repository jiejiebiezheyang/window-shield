cmake_minimum_required(VERSION 3.15)
project(WindowShield VERSION 1.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    # 设置编译选项
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-municode)
endif()

# 生成版本资源文件
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/version.rc.in
    ${CMAKE_CURRENT_BINARY_DIR}/version.rc
    @ONLY
)
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/icon.ico
    ${CMAKE_CURRENT_BINARY_DIR}/icon1.ico
    COPYONLY
)

# 设置源文件
file(GLOB_RECURSE  SOURCES src/*.cpp src/*.c)

add_executable(${PROJECT_NAME} WIN32 
    ${SOURCES}
    ${CMAKE_CURRENT_BINARY_DIR}/version.rc
)

# 指定头文件搜索路径
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 链接库
target_link_libraries(${PROJECT_NAME} PRIVATE
    user32
    dwmapi
    psapi
    kernel32
    comctl32
    advapi32
    Shell32.lib
    winhttp.lib
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    APP_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    APP_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    APP_VERSION_PATCH=${PROJECT_VERSION_PATCH}
)

if(WIN32)
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        UNICODE
        _UNICODE
    )
endif()