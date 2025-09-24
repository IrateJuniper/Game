cmake_minimum_required(VERSION 3.5)
project(QT_Practice)

set(CMAKE_CXX_STANDARD 17)
include_directories(include)

find_package(Qt5 COMPONENTS Widgets Core Gui  Test REQUIRED)


# file(GLOB SOURCE src/*.cpp)

add_executable(QT_Practice check.cpp)

target_link_libraries(QT_Practice
    Qt5::Widgets
    Qt5::Core
    Qt5::Gui
    Qt5::Test
)