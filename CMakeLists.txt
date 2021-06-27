project(division)
cmake_minimum_required(VERSION 3.13.3)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_property(GLOBAL PROPERTY PREDEFINED_TARGETS_FOLDER "CMakeTargets")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOMOC ON)
find_package(Qt5 COMPONENTS Core Widgets REQUIRED)

#include_directories(${QT_INCLUDES} ${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

add_definitions("-g")

set(division_UI reciplistdialog.ui)
QT5_WRAP_UI( division_UI_CPP ${division_UI} )

set(division_SRCS ${division_UI_CPP} reciprocalmodel.cpp reciprocal.cpp reciplistdialog.cpp division.cpp main.cpp)
add_executable(division ${division_SRCS})
target_link_libraries(division Qt5::Core Qt5::Widgets)
