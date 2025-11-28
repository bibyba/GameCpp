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
    FloatingTextManager.cpp
    StartScreen.cpp
)

target_include_directories(game PRIVATE include)

target_link_libraries(game PRIVATE common_lib)
