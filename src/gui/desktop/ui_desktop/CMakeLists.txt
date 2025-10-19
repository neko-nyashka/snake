cmake_minimum_required(VERSION 3.16)

project(brick_games_desktop VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)


set(COMMON_UI_SOURCES
    board.cpp
    board.h
    sidebar.cpp
    sidebar.h
    mainwindow.cpp
    mainwindow.h
)


set(TETRIS_SOURCES
    ../../../brick_game/both/game.c
    ../../../brick_game/tetris/backend.c
)

set(TETRIS_HEADERS
    ../../../brick_game/both/game.h
    ../../../brick_game/tetris/backend.h
)


set(SNAKE_SOURCES
    ../../../brick_game/both/game.cpp
    ../../../brick_game/snake/model/model.cpp
)

set(SNAKE_HEADERS
    ../../../brick_game/both/game.h
    ../../../brick_game/snake/model/model.h
)


add_library(tetris_backend STATIC
    ${TETRIS_SOURCES}
    ${TETRIS_HEADERS}
)

target_include_directories(tetris_backend PUBLIC
    ../../../brick_game/both
    ../../../brick_game/tetris
)

set_target_properties(tetris_backend PROPERTIES
    LINKER_LANGUAGE C
)


add_library(snake_backend STATIC
    ${SNAKE_SOURCES}
    ${SNAKE_HEADERS}
)

target_include_directories(snake_backend PUBLIC
    ../../../brick_game/both
    ../../../brick_game/snake/model
)

set_target_properties(snake_backend PROPERTIES
    LINKER_LANGUAGE CXX
)


qt_add_executable(tetris
    main_tetris.cpp
    ${COMMON_UI_SOURCES}
)

target_link_libraries(tetris PRIVATE
    Qt6::Widgets
    tetris_backend
)


qt_add_executable(snake
    main_snake.cpp
    ${COMMON_UI_SOURCES}
)

target_link_libraries(snake PRIVATE
    Qt6::Widgets
    snake_backend
)

set_target_properties(tetris snake PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    WIN32_EXECUTABLE TRUE
)
