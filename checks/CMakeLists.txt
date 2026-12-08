# The checks CI runs on every push, from M1 to M6. None of them opens a
# window: they read your code and call your game's logic (game_core)
# directly, with AddressSanitizer + UndefinedBehaviorSanitizer in CI.
# Don't change this folder: your own tests go into tests/ (M6).
#
# Locally (CLion, MinGW) they run without sanitizers: All CTest -> Run.
#
#   logic_has_no_raylib         M1-M6: only main.cpp and render.h/.cpp use
#                               raylib, and game_core isn't linked with it
#   levels_reject_broken_files  from M4 (src/level.h): load_level gives a
#                               clear error for a missing or broken file
#   scores_survive_broken_files from M5 (src/scores.h): load_scores starts
#                               empty without a file, survives a broken one

set(SRC ${PROJECT_SOURCE_DIR}/src)

set(core_links "")
if(TARGET game_core)
    get_target_property(core_links game_core LINK_LIBRARIES)
endif()
add_test(NAME logic_has_no_raylib
         COMMAND ${CMAKE_COMMAND} -DSRC=${SRC} "-DCORE_LINKS=${core_links}"
                 -P ${CMAKE_CURRENT_SOURCE_DIR}/no_raylib.cmake)
set_tests_properties(logic_has_no_raylib PROPERTIES LABELS checks)

if(EXISTS ${SRC}/level.h AND TARGET game_core)
    add_executable(level_check level_check.cpp)
    target_link_libraries(level_check PRIVATE game_core)
    target_include_directories(level_check PRIVATE ${SRC})
    add_test(NAME levels_reject_broken_files
             COMMAND level_check broken-levels ${CMAKE_CURRENT_BINARY_DIR}/level-work
             WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    set_tests_properties(levels_reject_broken_files PROPERTIES LABELS checks TIMEOUT 60)
endif()

if(EXISTS ${SRC}/scores.h AND TARGET game_core)
    add_executable(scores_check scores_check.cpp)
    target_link_libraries(scores_check PRIVATE game_core)
    target_include_directories(scores_check PRIVATE ${SRC})
    add_test(NAME scores_survive_broken_files
             COMMAND scores_check broken-scores ${CMAKE_CURRENT_BINARY_DIR}/scores-work
             WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    set_tests_properties(scores_survive_broken_files PROPERTIES LABELS checks TIMEOUT 60)
endif()
