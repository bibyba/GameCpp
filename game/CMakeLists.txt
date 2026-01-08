add_executable(game
    src/Main/Menu.cpp
    src/Game/Game.cpp
    src/GameResources/GameResources.cpp 
    src/Hero/Hero.cpp
    src/Platform/Platform.cpp
    src/PlatformSystem/PlatformSystem.cpp
    src/Score/Score.cpp
    src/BulletSystem/BulletSystem.cpp
    src/UIHelpers/UIHelpers.cpp
    src/FloatingTextManager/FloatingTextManager.cpp
    src/Enemy/Enemy.cpp
    src/Item/Item.cpp
    src/GameOver/GameOver.cpp
    src/Rate/Rate.cpp
    src/UI/UI.cpp
)

target_include_directories(game PRIVATE 
    src/BulletSystem
    src/Enemy
    src/FloatingTextManager
    src/Game
    src/GameOver
    src/GameResources
    src/Hero
    src/Item
    src/Platform
    src/PlatformSystem
    src/Rate
    src/Score
    src/UI
    src/UIHelpers
    src/Main
    src/StartScreen
    src/Constants
)

target_link_libraries(game PRIVATE common_lib)
