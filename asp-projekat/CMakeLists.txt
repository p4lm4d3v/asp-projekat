cmake_minimum_required(VERSION 4.1)
project(asp_projekat)

set(CMAKE_CXX_STANDARD 20)

add_executable(asp_projekat main.cpp
        lcg/LCG.cpp
        lcg/LCG.h
        test/tests/LCGTest.cpp
        test/tests/LCGTest.h
        test/Tests.cpp
        test/Tests.h
        test/ITest.h
        game/GameState.cpp
        game/GameState.h
        game/Player.cpp
        game/Player.h
        util/IVec2.h
        game/Game.cpp
        game/Game.h
        util/Util.cpp
        util/Util.h
        util/Util.h
        game/main-menu/MainMenu.cpp
        game/main-menu/MainMenu.h
        game/play-menu/PlayMenu.cpp
        game/play-menu/PlayMenu.h
)

target_include_directories(asp_projekat PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})