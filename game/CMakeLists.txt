add_executable(game
    menu.cpp
    game.cpp
    GameResources.h
    GameResources.cpp 
)

target_link_libraries(game PRIVATE common_lib)
