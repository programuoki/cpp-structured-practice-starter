# The game. In M1 you split it into modules: the rules go into the library
# game_core (plain C++, no raylib), the drawing into render.cpp, and main.cpp
# only starts the game. Every new logic file (level.cpp, scores.cpp) is
# added to game_core here.

cmake_minimum_required(VERSION 3.21)
project(game LANGUAGES C CXX)

# C++20, as in the course: no GNU extensions.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# raylib: CMake downloads it and builds it the first time (a minute or two),
# then reuses it. You install nothing. raylib is written in C; you use its
# plain C API (InitWindow, DrawRectangle, IsKeyPressed, ...).
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
    URL_HASH SHA256=aea98ecf5bc5c5e0b789a76de0083a21a70457050ea4cc2aec7566935f5e258e)
FetchContent_MakeAvailable(raylib)
# raylib's header is not your code: its warnings are not your errors.
get_target_property(RAYLIB_INCLUDE raylib INTERFACE_INCLUDE_DIRECTORIES)
set_target_properties(raylib PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${RAYLIB_INCLUDE}")

# From here on it is your code: every warning is an error.
add_compile_options(-Wall -Wextra -Werror -pedantic -Wvla)

# AddressSanitizer + UndefinedBehaviorSanitizer. MinGW (CLion on Windows)
# has no sanitizers, so they are on only in GitHub CI (the "ci" preset,
# Linux). raylib itself is built above, without them. _GLIBCXX_ASSERTIONS
# makes [] of std::vector, std::array and std::string check the index too.
option(COURSE_SANITIZE "Build with ASan + UBSan" OFF)
if(COURSE_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all
                        -fno-omit-frame-pointer -g -D_GLIBCXX_ASSERTIONS)
    add_link_options(-fsanitize=address,undefined)
endif()

# MinGW: the C++ runtime goes into the .exe itself, so the program also runs
# outside CLion (from a terminal, or copied elsewhere) without asking for
# libstdc++-6.dll.
if(MINGW)
    add_link_options(-static)
endif()

# The program: a window. GAME_DIR is this folder: main.cpp starts there, so
# levels/ and the scores file are found however you run the game.
add_executable(game src/main.cpp)
target_link_libraries(game PRIVATE raylib)
target_compile_definitions(game PRIVATE GAME_DIR="${PROJECT_SOURCE_DIR}")

enable_testing()

# The checks CI runs on every push: they don't open a window. Don't change
# them; your own tests go into tests/ (M6).
add_subdirectory(checks)
