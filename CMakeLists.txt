cmake_minimum_required(VERSION 3.21..3.31)
if(CMAKE_HOST_APPLE AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "15.0" CACHE STRING "Minimum supported macOS version")
endif()
project(final-fantasy-vii-pc VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(PSYZ_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/psyz)
if(NOT EXISTS ${PSYZ_DIR}/psyz/CMakeLists.txt)
    message(FATAL_ERROR "PsyZ is missing. Run: git submodule update --init third_party/psyz && "
                        "git -C third_party/psyz submodule update --init external/SDL")
endif()
# Changes to PsyZ that are not in the pinned version yet. One that is there already is left alone.
file(GLOB psyz_patches CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/patches/psyz/*.patch)
foreach(patch IN LISTS psyz_patches)
    execute_process(COMMAND git apply --reverse --check ${patch}
        WORKING_DIRECTORY ${PSYZ_DIR} RESULT_VARIABLE missing OUTPUT_QUIET ERROR_QUIET)
    if(missing)
        execute_process(COMMAND git apply ${patch} WORKING_DIRECTORY ${PSYZ_DIR} RESULT_VARIABLE failed)
        if(failed)
            message(FATAL_ERROR "${patch} does not fit third_party/psyz")
        endif()
    endif()
endforeach()
add_subdirectory(${PSYZ_DIR}/psyz ${CMAKE_CURRENT_BINARY_DIR}/psyz)
target_compile_definitions(psyz PRIVATE __psyz)

set(CHDR_WANT_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/libchdr EXCLUDE_FROM_ALL)
target_link_libraries(psyz PUBLIC chdr-static)

include(FetchContent)
FetchContent_Declare(ff7_json URL https://github.com/DaveGamble/cJSON/archive/refs/tags/v1.7.19.tar.gz
    URL_HASH SHA256=7fa616e3046edfa7a28a32d5f9eacfd23f92900fe1f8ccd988c1662f30454562 SOURCE_SUBDIR ff7-unused)
FetchContent_Declare(ff7_zip URL https://github.com/richgel999/miniz/archive/refs/tags/3.1.1.tar.gz
    URL_HASH SHA256=8bb29c7bd6f22356e5583e794bed4a0b3e6dfcbcadb49974fc9270ccca1e5557 SOURCE_SUBDIR ff7-unused)
FetchContent_MakeAvailable(ff7_json ff7_zip)
add_library(ff7_download_json STATIC ${ff7_json_SOURCE_DIR}/cJSON.c)
target_include_directories(ff7_download_json PUBLIC ${ff7_json_SOURCE_DIR})
file(WRITE ${ff7_zip_BINARY_DIR}/miniz_export.h "#define MINIZ_EXPORT\n")
add_library(ff7_download_zip STATIC ${ff7_zip_SOURCE_DIR}/miniz.c ${ff7_zip_SOURCE_DIR}/miniz_zip.c
    ${ff7_zip_SOURCE_DIR}/miniz_tinfl.c ${ff7_zip_SOURCE_DIR}/miniz_tdef.c)
target_include_directories(ff7_download_zip PUBLIC ${ff7_zip_SOURCE_DIR} ${ff7_zip_BINARY_DIR})
target_compile_definitions(ff7_download_zip PUBLIC MINIZ_NO_ZLIB_COMPATIBLE_NAMES)
if(NOT WIN32)
    target_compile_definitions(ff7_download_zip PRIVATE _POSIX_C_SOURCE=200809L)
endif()
add_library(ff7_download_deps INTERFACE)
target_link_libraries(ff7_download_deps INTERFACE ff7_download_json ff7_download_zip)
if(APPLE)
    target_link_libraries(ff7_download_deps INTERFACE "-lcurl")
else()
    find_package(CURL REQUIRED)
    target_link_libraries(ff7_download_deps INTERFACE CURL::libcurl)
endif()

option(FF7_SANITIZE "Build with AddressSanitizer" OFF)

# What all sources of the game and its host layer share.
add_library(ff7_flags INTERFACE)
target_include_directories(ff7_flags INTERFACE include/PREVIEWS include)
target_include_directories(ff7_flags SYSTEM INTERFACE ${PSYZ_DIR}/psyz/include)
target_compile_definitions(ff7_flags INTERFACE __psyz VERSION_PREVIEWS RETAIL_USA)
target_compile_options(ff7_flags INTERFACE
    -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -fcommon -fgnu89-inline -fno-builtin -g -fno-omit-frame-pointer
    -Wno-everything -Werror=pointer-to-int-cast -Werror=int-to-pointer-cast -Werror=int-conversion
    -Werror=implicit-function-declaration -Werror=incompatible-pointer-types -Werror=return-type
    -Werror=shift-count-overflow)
if(FF7_SANITIZE)
    target_compile_options(ff7_flags INTERFACE -fsanitize=address -fsanitize-recover=address)
    add_link_options(-fsanitize=address)
endif()

# The modules of the game, see src/modules.txt. Each has its own objects, between the two marks of src/host/module.c:
# the order of the objects in the program is what tells the variables of the modules apart.
file(STRINGS src/modules.txt module_lines REGEX "^[^#]")
list(TRANSFORM module_lines REPLACE "^\\[(.*)\\]$" "{\\1}")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS src/modules.txt)
set(modules "")
foreach(line IN LISTS module_lines)
    if(line MATCHES "^\\{([a-z0-9_]+)\\}$")
        set(module ${CMAKE_MATCH_1})
        list(APPEND modules ${module})
        set(sources_${module} "")
    else()
        list(APPEND sources_${module} ${line})
    endif()
endforeach()

set(game_objects "")
set(table "// Written by CMakeLists.txt.\n#include <host/overlay.h>\n")
set(rows "")
foreach(module IN LISTS modules)
    add_library(begin_${module} OBJECT src/host/module.c)
    add_library(game_${module} OBJECT ${sources_${module}})
    add_library(end_${module} OBJECT src/host/module.c)
    target_compile_definitions(end_${module} PRIVATE HOST_MODULE_END)
    foreach(part begin game end)
        target_link_libraries(${part}_${module} PRIVATE ff7_flags)
        target_compile_options(${part}_${module} PRIVATE
            -include ${CMAKE_CURRENT_SOURCE_DIR}/src/namespaces/${module}.h)
        list(APPEND game_objects $<TARGET_OBJECTS:${part}_${module}>)
    endforeach()
    foreach(part begin end)
        target_compile_definitions(${part}_${module} PRIVATE MODULE=${module}
            MODULE_LIST="${CMAKE_CURRENT_SOURCE_DIR}/src/overlays/${module}.inc")
    endforeach()
    string(APPEND table "extern const HostModule host_module_${module};\n")
    string(APPEND rows "    &host_module_${module},\n")
endforeach()
set_property(SOURCE src/PREVIEWS/main/main.c src/retail/main/main.c APPEND PROPERTY COMPILE_DEFINITIONS main=GameMain)
file(CONFIGURE OUTPUT modules.c CONTENT "${table}\nconst HostModule* const g_HostModules[] = {\n${rows}    NULL,\n};\n")

add_library(ff7_host OBJECT
    src/host/disc.c src/host/memory.c src/host/overlay.c src/host/sdk.c src/host/stream.c src/host/tmd.c
    ${CMAKE_CURRENT_BINARY_DIR}/modules.c)
target_link_libraries(ff7_host PRIVATE ff7_flags chdr-static)
target_include_directories(ff7_host PRIVATE ${PSYZ_DIR}/external/SDL/include)

if(FF7_SANITIZE AND EXISTS ${CMAKE_CURRENT_BINARY_DIR}/commons.c) # tools/port/guard_commons.py
    target_sources(ff7_host PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/commons.c)
endif()

add_executable(final-fantasy-vii-pc
    src/port/disc_picker.c src/port/discs.c src/port/enhancements.c src/port/hd_backgrounds.c
    src/port/hd_downloader.c src/port/main.c src/port/memory_cards.c src/port/menu_art.c src/port/options.c
    src/port/settings.c src/port/window_picture.c ${game_objects} $<TARGET_OBJECTS:ff7_host>)
target_link_libraries(final-fantasy-vii-pc PRIVATE ff7_flags psyz ff7_download_deps)
# The shaders of SDL's own renderer show the options menu.
target_include_directories(final-fantasy-vii-pc PRIVATE third_party/psyz/external/SDL/src/render/gpu/shaders)

include(CTest)
if(BUILD_TESTING)
    add_executable(host_test tests/port/host_test.c src/port/disc_picker.c src/port/discs.c src/port/enhancements.c
        src/port/hd_backgrounds.c src/port/memory_cards.c src/port/settings.c src/host/disc.c src/host/memory.c)
    target_link_libraries(host_test PRIVATE ff7_flags psyz ff7_download_json)
    add_test(NAME host COMMAND host_test)
    set(FF7_DISC "$ENV{FF7_DISC}" CACHE FILEPATH "CUE file of disc 1, for the tests that start the game")
    if(FF7_DISC)
        # Title, new game, first field and first battle; the world map; a minigame.
        foreach(place "field;1;12000" "world;3:1;4000" "battle;4:300;6000" "chocobo;7;4000")
            list(GET place 0 name)
            list(GET place 1 start)
            list(GET place 2 fields)
            add_test(NAME game_${name} COMMAND final-fantasy-vii-pc ${FF7_DISC})
            set_tests_properties(game_${name} PROPERTIES TIMEOUT 120 PASS_REGULAR_EXPRESSION "exit after ${fields} fields"
                ENVIRONMENT "PSYZ_HEADLESS=1;SDL_AUDIODRIVER=dummy;FF7_START=${start};FF7_FRAME_LIMIT=${fields};FF7_PAD=1600:800,1610:0,1900:1000,1905:0,1950:20,1955:0,2400:20,2405:0,2600:20,2605:0,2800:20,2805:0")
        endforeach()
        # A game that goes on with another disc changes to it and gets to the field, if that disc is found.
        foreach(disc 2 3)
            string(REPLACE "Disc 1" "Disc ${disc}" other "${FF7_DISC}")
            if(EXISTS "${other}" AND NOT other STREQUAL FF7_DISC)
                add_test(NAME game_disc${disc} COMMAND final-fantasy-vii-pc ${FF7_DISC})
                set_tests_properties(game_disc${disc} PROPERTIES TIMEOUT 120
                    PASS_REGULAR_EXPRESSION "overlay dschange.*overlay field.*exit after 4000 fields"
                    ENVIRONMENT "PSYZ_HEADLESS=1;SDL_AUDIODRIVER=dummy;FF7_TRACE_OVERLAYS=1;FF7_START=1;FF7_STORY_DISC=${disc};FF7_FRAME_LIMIT=4000;FF7_PAD=1600:800,1610:0,1900:1000,1905:0,1950:20,1955:0")
                list(APPEND others "${other}")
            endif()
        endforeach()
        # The first start: all files are chosen at once, in any order. Then the last disc is put in by the options menu.
        list(LENGTH others count)
        if(count EQUAL 2)
            string(REPLACE ";" "|" picked "${others};${FF7_DISC}")
            add_test(NAME game_choose_discs COMMAND final-fantasy-vii-pc)
            set_tests_properties(game_choose_discs PROPERTIES TIMEOUT 120
                PASS_REGULAR_EXPRESSION "disc 1 in the drive.*disc 3 in the drive.*exit after 1500 fields"
                ENVIRONMENT "PSYZ_HEADLESS=1;SDL_AUDIODRIVER=dummy;FF7_DISC=;FF7_TRACE_OVERLAYS=1;FF7_FRAME_LIMIT=1500;FF7_PICK=${picked};FF7_KEYS=1000:Escape,1010:Left,1020:Down,1030:Down,1040:Down,1050:Return,1070:Escape")
        endif()
        # Every page of the options menu, then its Quit game, long before the field limit.
        add_test(NAME game_options COMMAND final-fantasy-vii-pc ${FF7_DISC})
        set_tests_properties(game_options PROPERTIES TIMEOUT 120 FAIL_REGULAR_EXPRESSION "exit after"
            ENVIRONMENT "PSYZ_HEADLESS=1;SDL_AUDIODRIVER=dummy;FF7_FRAME_LIMIT=1500;FF7_KEYS=300:Escape,310:Tab,320:Tab,330:Tab,340:Tab,345:Tab,350:Escape,500:Escape,510:Up,520:Left,530:Return,540:Return")
    endif()
endif()
