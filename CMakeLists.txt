cmake_minimum_required(VERSION 3.24)
project(FogReveal LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dobby: add as a submodule at third_party/Dobby, see build commands in the README of this delivery.
set(DOBBY_GENERATE_SHARED OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/Dobby EXCLUDE_FROM_ALL)

add_library(FogReveal SHARED
    src/main.cpp
    src/macho_image.cpp
)

target_include_directories(FogReveal PRIVATE src)
target_link_libraries(FogReveal PRIVATE dobby)
target_compile_options(FogReveal PRIVATE -fvisibility=hidden -Wall -Wextra)

set_target_properties(FogReveal PROPERTIES
    OUTPUT_NAME FogReveal
    PREFIX "lib"
    SUFFIX ".dylib"
)
