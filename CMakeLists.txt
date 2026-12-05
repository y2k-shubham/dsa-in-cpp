cmake_minimum_required(VERSION 3.21)
project(dsa_in_cpp C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Each .c/.cpp file is its own standalone executable (every file has its own
# main()), so CLion's gutter Run/Debug icon builds only the file you are on.
# New files are picked up automatically (CONFIGURE_DEPENDS): no manual edits.

# AppleClang has no <bits/stdc++.h>; this shim provides it.
include_directories(${CMAKE_SOURCE_DIR}/.cmake-shims)

file(GLOB_RECURSE DSA_SOURCES CONFIGURE_DEPENDS
        RELATIVE ${CMAKE_SOURCE_DIR} "*.cpp" "*.c")

foreach (src IN LISTS DSA_SOURCES)
    if (src MATCHES "^(cmake-build[^/]*|\\.idea|\\.git|\\.vscode|\\.multiq|\\.cmake-shims)/")
        continue()
    endif ()

    get_filename_component(name "${src}" NAME_WE)
    string(MAKE_C_IDENTIFIER "${name}" target)
    if (TARGET ${target})
        # Same basename in another folder: disambiguate with a short path hash.
        string(MD5 hash "${src}")
        string(SUBSTRING "${hash}" 0 6 hash)
        set(target "${target}_${hash}")
    endif ()

    add_executable(${target} EXCLUDE_FROM_ALL "${src}"
            "LeetCode/DynamicProgramming/(incomplete)-leetcode-1871-jump-game-vii.cpp")
    set_target_properties(${target} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
endforeach ()
