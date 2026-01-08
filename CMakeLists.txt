cmake_minimum_required(VERSION 3.8 FATAL_ERROR)

project(game)

find_package(Freetype REQUIRED)
find_package(JPEG REQUIRED)
find_package(SFML 2 COMPONENTS window graphics system audio REQUIRED)

add_library(common_lib INTERFACE)

target_link_libraries(common_lib INTERFACE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
    freetype
    jpeg
    opengl32
    gdi32
    winmm
)

add_subdirectory(game)
