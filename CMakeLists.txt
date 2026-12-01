cmake_minimum_required(VERSION 3.21)
project(MYRAAAudioDownloader VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Network)

qt_add_executable(MYRAA_Audio_Downloader
    WIN32
    src/main.cpp
    src/MainWindow.h
    src/MainWindow.cpp
)

target_link_libraries(MYRAA_Audio_Downloader PRIVATE
    Qt6::Widgets
    Qt6::Network
)

if(MSVC)
    target_compile_options(MYRAA_Audio_Downloader PRIVATE /W4 /permissive-)
endif()

install(TARGETS MYRAA_Audio_Downloader
    RUNTIME DESTINATION .
)
