add_executable(game
    Menu.cpp
    Game.cpp
    GameResources.cpp 
    Hero.cpp
    Platform.cpp
    PlatformSystem.cpp
    Score.cpp
    BulletSystem.cpp
    UIHelpers.cpp
)

target_link_libraries(game PRIVATE common_lib)
