add_executable(game
    Menu.cpp
    Game.cpp
    GameResources.cpp 
    Hero.cpp
)

target_link_libraries(game PRIVATE common_lib)
