cmake_minimum_required(VERSION 3.22.1)
project(main C)

if(NOT DEFINED SDL3_ROOT_DIR OR NOT EXISTS "${SDL3_ROOT_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "SDL3 source directory is required (SDL3_ROOT_DIR).")
endif()

set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
add_subdirectory("${SDL3_ROOT_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/SDL3")

add_library(main SHARED main.c)
target_link_libraries(main PRIVATE SDL3::SDL3)
