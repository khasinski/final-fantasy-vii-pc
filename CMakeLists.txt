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
# src/host/sdk.c overrides CdDiskReady and CdGetDiskType; drop psyz's type.c so whole-archive linking has no duplicates.
get_target_property(psyz_srcs psyz SOURCES)
list(FILTER psyz_srcs EXCLUDE REGEX "libcd/type\\.c$")
set_target_properties(psyz PROPERTIES SOURCES "${psyz_srcs}")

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
set(FF7_VERSIONS "USA;PAL;PAL_FR;PAL_DE;PAL_ES;PAL_ES_REV1;JP;JP_INT" CACHE STRING "Retail versions to build")

# What all sources of the game and its host layer share.
add_library(ff7_flags INTERFACE)
target_include_directories(ff7_flags INTERFACE include/PREVIEWS include)
target_include_directories(ff7_flags SYSTEM INTERFACE ${PSYZ_DIR}/psyz/include)
target_compile_definitions(ff7_flags INTERFACE __psyz VERSION_PREVIEWS)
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

file(STRINGS src/overlays/shared_magic.txt shared_magic_modules REGEX "^[^#]")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS src/overlays/shared_magic.txt)

# Check if any RETAIL_AFTER_JP version is enabled so we only compile shared magic objects when needed.
set(need_shared_magic OFF)
foreach(ver IN LISTS FF7_VERSIONS)
    if(NOT ver STREQUAL "JP")
        set(need_shared_magic ON)
    endif()
endforeach()

if(need_shared_magic)
    foreach(module IN LISTS shared_magic_modules)
        add_library(shared_game_${module} OBJECT ${sources_${module}})
        set_target_properties(shared_game_${module} PROPERTIES POSITION_INDEPENDENT_CODE ON)
        target_link_libraries(shared_game_${module} PRIVATE ff7_flags)
        target_compile_definitions(shared_game_${module} PRIVATE RETAIL_USA)
        target_compile_options(shared_game_${module} PRIVATE
            -include ${CMAKE_CURRENT_SOURCE_DIR}/src/namespaces/${module}.h)
    endforeach()
endif()

set_property(SOURCE src/PREVIEWS/main/main.c src/retail/main/main.c APPEND PROPERTY COMPILE_DEFINITIONS main=GameMain)

add_library(ff7_host OBJECT
    src/host/disc.c src/host/engine.c src/host/memory.c src/host/sdk.c src/host/stream.c src/host/tmd.c)
target_link_libraries(ff7_host PRIVATE ff7_flags chdr-static)
target_include_directories(ff7_host PRIVATE ${PSYZ_DIR}/external/SDL/include)

add_executable(final-fantasy-vii-pc
    src/port/disc_picker.c src/port/discs.c src/port/enhancements.c src/port/hd_backgrounds.c
    src/port/hd_downloader.c src/port/main.c src/port/memory_cards.c src/port/menu_art.c src/port/options.c
    src/port/settings.c src/port/window_picture.c $<TARGET_OBJECTS:ff7_host>)
set_target_properties(final-fantasy-vii-pc PROPERTIES ENABLE_EXPORTS ON)
target_link_libraries(final-fantasy-vii-pc PRIVATE ff7_flags psyz ff7_download_deps)
if(WIN32)
    target_sources(final-fantasy-vii-pc PRIVATE tools/release/ff7.rc)
endif()
if(APPLE)
    target_link_options(final-fantasy-vii-pc PRIVATE -Wl,-force_load,$<TARGET_FILE:psyz>)
elseif(WIN32)
    target_link_options(final-fantasy-vii-pc PRIVATE -Wl,--export-all-symbols
        -Wl,--whole-archive $<TARGET_FILE:psyz> -Wl,--no-whole-archive)
else()
    target_link_options(final-fantasy-vii-pc PRIVATE -Wl,--whole-archive $<TARGET_FILE:psyz> -Wl,--no-whole-archive)
endif()
# The shaders of SDL's own renderer show the options menu.
target_include_directories(final-fantasy-vii-pc PRIVATE third_party/psyz/external/SDL/src/render/gpu/shaders)

# Build one loadable engine plugin per enabled retail version in versions/ff7_<ver>.<ext>.
foreach(ver IN LISTS FF7_VERSIONS)
    string(TOLOWER "${ver}" ver_lower)
    set(ver_objects "")
    set(table "// Written by CMakeLists.txt (${ver}).\n#include <host/overlay.h>\n")
    set(rows "")
    foreach(module IN LISTS modules)
        set(ov_inc "${CMAKE_CURRENT_SOURCE_DIR}/src/overlays/${ver}/${module}.inc")
        if(NOT EXISTS "${ov_inc}")
            continue()
        endif()
        add_library(begin_${ver_lower}_${module} OBJECT src/host/module.c)
        add_library(end_${ver_lower}_${module} OBJECT src/host/module.c)
        target_compile_definitions(end_${ver_lower}_${module} PRIVATE HOST_MODULE_END)
        foreach(part begin end)
            set_target_properties(${part}_${ver_lower}_${module} PROPERTIES POSITION_INDEPENDENT_CODE ON)
            target_link_libraries(${part}_${ver_lower}_${module} PRIVATE ff7_flags)
            target_compile_definitions(${part}_${ver_lower}_${module} PRIVATE
                RETAIL_${ver} MODULE=${module} MODULE_LIST="${ov_inc}")
            target_compile_options(${part}_${ver_lower}_${module} PRIVATE
                -include ${CMAKE_CURRENT_SOURCE_DIR}/src/namespaces/${module}.h)
        endforeach()

        if(NOT ver STREQUAL "JP" AND module IN_LIST shared_magic_modules)
            set(game_target shared_game_${module})
        else()
            set(mod_sources ${sources_${module}})
            if(ver STREQUAL "JP" OR ver STREQUAL "JP_INT")
                list(TRANSFORM mod_sources REPLACE "^src/retail/main/menuwin\\.c$" "src/PREVIEWS/main/menuwin.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/cnfgmenu/cnfgmenu\\.c$" "src/PREVIEWS/overlays/cnfgmenu/cnfgmenu.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/formmenu/formmenu\\.c$" "src/PREVIEWS/overlays/formmenu/formmenu.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/mgicmenu/mgicmenu\\.c$" "src/PREVIEWS/overlays/mgicmenu/mgicmenu.c")
            endif()
            if(ver STREQUAL "JP")
                list(TRANSFORM mod_sources REPLACE "^src/retail/main/unzip\\.c$" "src/PREVIEWS/main/unzip.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/savemenu/savemenu\\.c$" "src/PREVIEWS/overlays/savemenu/savemenu.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/shopmenu/shopmenu\\.c$" "src/PREVIEWS/overlays/shopmenu/shopmenu.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/statmenu/statmenu\\.c$" "src/PREVIEWS/overlays/statmenu/statmenu.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/snobo2/menu\\.c$" "src/retail/snobo2/menu_jp.c")
                if(module STREQUAL "snobo2")
                    list(APPEND mod_sources "src/retail/snobo2/menu_data_jp.c")
                endif()
                list(TRANSFORM mod_sources REPLACE "^src/retail/submar/sea_cut\\.c$" "src/retail/submar/sea_split.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/magic/geki2\\.c$" "src/retail/magic/geki2_jp.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/magic/geki2_update\\.c$" "src/retail/magic/geki2_update_jp.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/magic/geki2_puff\\.c$" "src/retail/magic/debris_short_detached.c")
                list(TRANSFORM mod_sources REPLACE "^src/retail/magic/geki2_wave\\.c$" "src/retail/magic/shockwave_15.c")
                if(module STREQUAL "magic_geki2")
                    list(FILTER mod_sources EXCLUDE REGEX "^src/retail/magic/impact_exact_2800\\.c$")
                endif()
                list(TRANSFORM mod_sources REPLACE "^src/retail/magic_geki2/geki2_data\\.c$" "src/retail/magic_geki2/geki2_data_jp.c")
                if(module STREQUAL "magic_gaisei")
                    list(APPEND mod_sources "src/retail/magic_gaisei/gaisei_smokes_jp.c")
                endif()
            endif()
            set(game_target game_${ver_lower}_${module})
            add_library(${game_target} OBJECT ${mod_sources})
            set_target_properties(${game_target} PROPERTIES POSITION_INDEPENDENT_CODE ON)
            target_link_libraries(${game_target} PRIVATE ff7_flags)
            target_compile_definitions(${game_target} PRIVATE RETAIL_${ver})
            target_compile_options(${game_target} PRIVATE
                -include ${CMAKE_CURRENT_SOURCE_DIR}/src/namespaces/${module}.h)
        endif()

        list(APPEND ver_objects
            $<TARGET_OBJECTS:begin_${ver_lower}_${module}>
            $<TARGET_OBJECTS:${game_target}>
            $<TARGET_OBJECTS:end_${ver_lower}_${module}>)
        string(APPEND table "extern const HostModule host_module_${module};\n")
        string(APPEND rows "    &host_module_${module},\n")
    endforeach()

    file(CONFIGURE OUTPUT modules_${ver_lower}.c
        CONTENT "${table}\nconst HostModule* const g_HostModules[] = {\n${rows}    NULL,\n};\n")

    add_library(ff7_${ver_lower} MODULE
        ${ver_objects}
        src/host/overlay.c
        src/host/engine_entry.c
        ${CMAKE_CURRENT_BINARY_DIR}/modules_${ver_lower}.c)
    set_target_properties(ff7_${ver_lower} PROPERTIES
        PREFIX ""
        SUFFIX "${CMAKE_SHARED_LIBRARY_SUFFIX}"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/versions"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/versions")
    target_link_libraries(ff7_${ver_lower} PRIVATE ff7_flags)
    target_compile_definitions(ff7_${ver_lower} PRIVATE
        FF7_ENGINE_PLUGIN
        RETAIL_${ver}
        FF7_VERSION_NAME="${ver}"
        OVERLAY_ENTRIES_INC="${CMAKE_CURRENT_SOURCE_DIR}/src/overlays/${ver}/entries.inc")
    if(APPLE)
        add_dependencies(ff7_${ver_lower} final-fantasy-vii-pc)
        target_link_options(ff7_${ver_lower} PRIVATE -Wl,-bundle_loader,$<TARGET_FILE:final-fantasy-vii-pc>)
    elseif(WIN32)
        target_link_libraries(ff7_${ver_lower} PRIVATE final-fantasy-vii-pc)
    else()
        add_dependencies(ff7_${ver_lower} final-fantasy-vii-pc)
    endif()
endforeach()

include(CTest)
if(BUILD_TESTING)
    add_executable(host_test tests/port/host_test.c src/port/disc_picker.c src/port/discs.c src/port/enhancements.c
        src/port/hd_backgrounds.c src/port/memory_cards.c src/port/settings.c src/host/disc.c src/host/engine.c
        src/host/memory.c)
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
