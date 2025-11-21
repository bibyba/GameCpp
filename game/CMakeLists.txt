add_executable(game
    menu.cpp
    game.cpp 
)

target_link_libraries(game PRIVATE common_lib)
