cmake_minimum_required(VERSION 3.16)
project(TreasureGame)

set(CMAKE_CXX_STANDARD 17)

include_directories("C:/Users/mbmak/Desktop/SFML-2.6.1/include")
link_directories("C:/Users/mbmak/Desktop/SFML-2.6.1/lib")

add_executable(TreasureGame
        main.cpp
        Map.cpp
        Map.h
        Player.cpp
        Enemy.cpp
        Coin.cpp
        Coin.h

)

target_link_libraries(TreasureGame
        sfml-graphics
        sfml-window
        sfml-system
)
