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
        application/game/GameState.cpp
        application/game/GameState.h
        application/game/Player.cpp
        application/game/Player.h
        util/IVec2.h
        application/App.cpp
        application/App.h
        util/Util.cpp
        util/Util.h
        util/Util.h
        application/main-menu/MainMenu.cpp
        application/main-menu/MainMenu.h
        application/play-menu/PlayMenu.cpp
        application/play-menu/PlayMenu.h
        application/game/Game.cpp
        application/game/Game.h
        test/tests/PlayerTest.cpp
        test/tests/PlayerTest.h
        application/game/GameTypes.cpp
)

target_include_directories(asp_projekat PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})