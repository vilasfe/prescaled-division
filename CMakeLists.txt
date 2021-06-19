project(division)
cmake_minimum_required(VERSION 2.6)
find_package(Qt4 REQUIRED)

include_directories(${QT_INCLUDES} ${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

add_definitions("-g")

set(division_UI reciplistdialog.ui)
qt4_wrap_ui(division_UI_CPP ${division_UI})
set(division_SRCS ${division_UI_CPP} reciprocalmodel.cpp reciprocal.cpp reciplistdialog.cpp division.cpp main.cpp)
qt4_automoc(${division_SRCS})
add_executable(division ${division_SRCS})
target_link_libraries(division ${QT_QTCORE_LIBRARY} ${QT_QTGUI_LIBRARY})
