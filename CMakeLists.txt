cmake_minimum_required(VERSION 3.16)
project(mp4_2 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找必要的Qt模块
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Multimedia MultimediaWidgets)

qt_standard_project_setup()

qt_add_executable(mp4_2
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

# 链接必要的库
target_link_libraries(mp4_2 PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Multimedia
    Qt6::MultimediaWidgets
)

# 设置应用程序属性
set_target_properties(mp4_2 PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)
