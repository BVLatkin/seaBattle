cmake_minimum_required(VERSION 3.16)
project(SeaBattle LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Исходники в UTF-8 — иначе Visual Studio портит русский текст.
if(MSVC)
  add_compile_options(/utf-8)
endif()

include_directories(include)

# Логика игры без окна: поле, правила, ИИ и способности.
add_library(seabattle_core STATIC
  src/board.cpp
  src/game.cpp
  src/ai.cpp
  src/sonar.cpp
  src/torpedo.cpp
  src/smoke.cpp
  src/counterattack.cpp
)

# Тесты — собираются без raylib.
add_executable(board_test tests/board_test.cpp src/board.cpp)
add_executable(game_test tests/game_test.cpp)
target_link_libraries(game_test seabattle_core)

# Оконная версия. Если raylib не установлен, CMake скачает его сам
# (нужен интернет при первой сборке).
option(SEABATTLE_GUI "Собирать оконную версию (нужен raylib)" ON)
if(SEABATTLE_GUI)
  find_package(raylib QUIET)
  if(NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib
      URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz)
    FetchContent_MakeAvailable(raylib)
  endif()

  add_executable(seabattle src/main.cpp src/gui.cpp)
  target_link_libraries(seabattle seabattle_core raylib)

  # Шрифт с кириллицей кладём рядом с программой.
  add_custom_command(TARGET seabattle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:seabattle>/assets)
endif()
