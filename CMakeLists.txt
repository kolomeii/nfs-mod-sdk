cmake_minimum_required(VERSION 3.16)
project(NFSMODSDK LANGUAGES CXX)

if (NOT WIN32 OR CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "NFSMODSDK targets 32-bit Windows")
endif ()

# A mod builds only the game it targets: set(NFSMODSDK_GAMES MW05) before add_subdirectory().
set(NFSMODSDK_GAMES "MW05;UC08" CACHE STRING "Game profiles to build")
option(NFSMODSDK_BUILD_TESTS "Compile every SDK header on its own" OFF)

function(nfsmodsdk_configure_target target)
    set_target_properties(${target} PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES)
    if (MINGW)
        # -Wno-attributes: MinGW warns on valid x86 thiscall function pointers.
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wno-attributes -fno-exceptions -fno-rtti)
    endif ()
endfunction()

# Compiles each public header in its own translation unit against the target's include roots.
function(nfsmodsdk_add_header_check target root)
    if (NOT NFSMODSDK_BUILD_TESTS)
        return()
    endif ()
    file(GLOB_RECURSE headers CONFIGURE_DEPENDS RELATIVE "${root}" "${root}/*.h")
    set(sources "")
    foreach (header IN LISTS headers)
        string(MAKE_C_IDENTIFIER "${header}" name)
        set(source "${CMAKE_CURRENT_BINARY_DIR}/header_check/${name}.cpp")
        file(GENERATE OUTPUT "${source}" CONTENT "#include <${header}>\n")
        list(APPEND sources "${source}")
    endforeach ()
    add_library(${target}_HeaderCheck OBJECT ${sources})
    target_link_libraries(${target}_HeaderCheck PRIVATE ${target})
    nfsmodsdk_configure_target(${target}_HeaderCheck)
endfunction()

add_subdirectory(Core)
foreach (game IN LISTS NFSMODSDK_GAMES)
    add_subdirectory(Game.${game})
endforeach ()
