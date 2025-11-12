cmake_minimum_required(VERSION 3.8 FATAL_ERROR)

project(game)

set(SFML_STATIC_LIBRARIES TRUE)

find_package(Freetype REQUIRED)
find_package(JPEG REQUIRED)
find_package(SFML 2 COMPONENTS window graphics system REQUIRED)

add_library(common_lib INTERFACE)

target_compile_definitions(common_lib INTERFACE SFML_STATIC)

target_link_libraries(common_lib INTERFACE
    sfml-graphics-s
    sfml-window-s
    sfml-system-s
    freetype
    jpeg
    opengl32
    gdi32
    winmm
)

add_subdirectory(game)
