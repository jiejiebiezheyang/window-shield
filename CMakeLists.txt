cmake_minimum_required(VERSION 3.15)
project(WindowShield LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-municode)
endif()

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/WindowHandler.cpp
    src/Updater.cpp
)

# 设置 OpenSSL 根目录
set(OPENSSL_ROOT_DIR "C:/Program Files/OpenSSL-Win64")
find_package(OpenSSL REQUIRED)

set(HEADERS
    src/MainWindow.h
    src/WindowHandler.h
    src/Updater.h
    src/httplib.h
)

# json 
add_executable(${PROJECT_NAME} WIN32 ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    user32
    dwmapi
    psapi
    kernel32
    comctl32
    advapi32
    Shell32.lib
    OpenSSL::SSL 
    OpenSSL::Crypto
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    UNICODE
    _UNICODE
)
