# no_raylib.cmake - the check logic_has_no_raylib (checks/CMakeLists.txt).
#
# The game's rules are plain C++: only main.cpp and render.h/render.cpp may
# include raylib.h, and the library game_core must not be linked with
# raylib. Then the rules can be tested without a window (M6), in CI too.
#
#   -DSRC=<the project's src/>  -DCORE_LINKS=<game_core's link libraries>

cmake_policy(VERSION 3.21)

# fail(<what> <problem> <how to fix>): prints the three lines as they are
# (message(NOTICE) doesn't rewrap them) and fails the check.
function(fail what problem fix)
    message(NOTICE "FAILED: ${what}\nProblem: ${problem}\nHow to fix: ${fix}")
    message(FATAL_ERROR "logic_has_no_raylib failed")
endfunction()

set(allowed main.cpp render.h render.cpp)
set(bad "")
file(GLOB files RELATIVE ${SRC} ${SRC}/*.h ${SRC}/*.hpp ${SRC}/*.cpp ${SRC}/*/*.h ${SRC}/*/*.cpp)
foreach(f IN LISTS files)
    get_filename_component(name ${f} NAME)
    if(name IN_LIST allowed)
        continue()
    endif()
    file(STRINGS ${SRC}/${f} lines REGEX "^[ \t]*#[ \t]*include[ \t]*[<\"]raylib")
    if(lines)
        list(APPEND bad "src/${f}")
    endif()
endforeach()

if(bad)
    list(JOIN bad ", " bad_text)
    fail("raylib is used outside main.cpp and render.cpp"
         "raylib.h is included in ${bad_text}. The rules of the game must be plain C++, so that they can be tested without a window."
         "move the raylib calls (keys, drawing, time) into main.cpp or render.cpp. main.cpp turns a key into an Action for the logic; render.cpp draws a const Game&.")
endif()

if(CORE_LINKS MATCHES "raylib")
    fail("game_core is linked with raylib"
         "CMakeLists.txt links the library game_core with raylib. The rules of the game must build without raylib, so that the tests (M6) run without a window."
         "link only the program with raylib: target_link_libraries(game PRIVATE game_core raylib).")
endif()

message("ok: the rules (game_core) are plain C++; raylib is used only in main.cpp and render.cpp")
