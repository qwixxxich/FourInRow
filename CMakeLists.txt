cmake_minimum_required(VERSION 3.15)
project(FourInRow LANGUAGES CXX)

add_executable(FourInRow
    main.cpp
    Board.cpp
    Decor.cpp
    Decor.h
    Game.cpp
    GameCache.cpp
    Input.cpp
    Menu.cpp
    Name.cpp
    Render.cpp
    Scoreboard.cpp
)

target_compile_features(FourInRow PRIVATE cxx_std_17)
