cmake_minimum_required(VERSION 3.21)
project(CityTransport LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

function(enable_utf8 target_name)
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /utf-8)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(${target_name} PRIVATE
            -finput-charset=UTF-8
            -fexec-charset=UTF-8)
    endif()
endfunction()

# 核心算法库：继续使用全局数组和自由函数，不引入 Qt
add_library(transport_core STATIC
    allPaths.cpp
    graph.cpp
    cityMap.cpp
    fileio.cpp
    minHeap.cpp
    dijkstra.cpp
    floyd.cpp
    pathprinter.cpp
    connectivity.cpp
    mst.cpp
)
target_include_directories(transport_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
enable_utf8(transport_core)

# 原控制台程序
add_executable(transport_cli
    main.cpp
    menu.cpp
    menu.h
)
target_link_libraries(transport_cli PRIVATE transport_core)
enable_utf8(transport_cli)

# Qt Widgets 界面程序
qt_add_executable(transport_gui
    ui/main_ui.cpp
    ui/mainwindow.h
    ui/mainwindow.cpp
    ui/corebridge.h
    ui/corebridge.cpp
)
set_target_properties(transport_gui PROPERTIES WIN32_EXECUTABLE TRUE)
target_link_libraries(transport_gui PRIVATE transport_core Qt6::Widgets)
target_include_directories(transport_gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/ui)
enable_utf8(transport_gui)

message(STATUS "Build targets: transport_cli (console), transport_gui (Qt Widgets)")
