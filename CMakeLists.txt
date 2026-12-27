cmake_minimum_required(VERSION 3.16)

project(Snake VERSION 1.2.0 DESCRIPTION "Classic Snake game" LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(SNAKE_BUILD_TESTS "Build the tests (needs GoogleTest)" OFF)
option(SNAKE_WERROR "Treat compiler warnings as errors" OFF)
option(SNAKE_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(SNAKE_COVERAGE "Build for coverage measurement" OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets REQUIRED)

# Everything but main(), shared with the tests. The rules in game.cpp do not use Qt.
add_library(snake_core OBJECT
    res/resources.qrc
    src/game.cpp
    src/game.h
    src/mainwindow.cpp
    src/mainwindow.h
    src/snakewidget.cpp
    src/snakewidget.h)
target_include_directories(snake_core PUBLIC src)
target_link_libraries(snake_core PUBLIC Qt${QT_VERSION_MAJOR}::Widgets)
target_compile_definitions(snake_core PUBLIC SNAKE_VERSION="${PROJECT_VERSION}")
if(NOT MSVC)
    target_compile_options(snake_core PUBLIC
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast
        $<$<BOOL:${SNAKE_WERROR}>:-Werror>)
endif()
if(SNAKE_SANITIZE)
    set(sanitizers -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    target_compile_options(snake_core PUBLIC ${sanitizers})
    target_link_options(snake_core PUBLIC ${sanitizers})
endif()
if(SNAKE_COVERAGE)
    target_compile_options(snake_core PUBLIC --coverage -O0)
    target_link_options(snake_core PUBLIC --coverage)
endif()

add_executable(Snake src/main.cpp)
target_link_libraries(Snake PRIVATE snake_core)
set_target_properties(Snake PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER io.github.vetalguru.snake
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE)
if(WIN32)
    enable_language(RC)
    configure_file(res/snake.rc.in snake.rc @ONLY)
    target_sources(Snake PRIVATE "${PROJECT_BINARY_DIR}/snake.rc" res/snake.ico)
endif()

include(GNUInstallDirs)
install(TARGETS Snake
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
if(UNIX AND NOT APPLE)
    install(FILES res/snake.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES res/snake.png DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps)
    install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/snake RENAME copyright)
elseif(WIN32)
    configure_file(LICENSE LICENSE.txt COPYONLY)
    install(FILES "${PROJECT_BINARY_DIR}/LICENSE.txt" DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()
include(cmake/packages.cmake)

if(SNAKE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
