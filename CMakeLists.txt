
cmake_minimum_required(VERSION 3.21)

project(FontChanger VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

# Ask Geode to disable fmt consteval.
set(GEODE_DISABLE_FMT_CONSTEVAL ON CACHE BOOL "" FORCE)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "GEODE_SDK is not set.")
endif()

add_subdirectory(
    "$ENV{GEODE_SDK}"
    "${CMAKE_CURRENT_BINARY_DIR}/geode"
)

# Work around the fmt header overriding the consteval setting.
file(GLOB_RECURSE FMT_BASE_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/cpm-cache/fmt/*/include/fmt/base.h"
    "${CMAKE_CURRENT_BINARY_DIR}/cpm-cache/fmt/*/include/fmt/base.h"
)

foreach(FMT_HEADER IN LISTS FMT_BASE_HEADERS)
    file(READ "${FMT_HEADER}" FMT_CONTENT)

    string(REPLACE
        "#  define FMT_USE_CONSTEVAL 1"
        "#  define FMT_USE_CONSTEVAL 0"
        FMT_CONTENT "${FMT_CONTENT}"
    )

    string(REPLACE
        "#  define FMT_CONSTEVAL consteval"
        "#  define FMT_CONSTEVAL"
        FMT_CONTENT "${FMT_CONTENT}"
    )

    file(WRITE "${FMT_HEADER}" "${FMT_CONTENT}")
endforeach()

setup_geode_mod(${PROJECT_NAME})
