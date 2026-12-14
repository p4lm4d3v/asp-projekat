cmake_minimum_required(VERSION 4.1)
project(asp_projekat)

set(CMAKE_CXX_STANDARD 20)

add_executable(asp_projekat
        main.cpp

        lcg/LCG.cpp
        lcg/LCG.h

        test/tests/LCGTest.cpp
        test/tests/LCGTest.h
        test/Tests.cpp
        test/Tests.h
        test/ITest.h
        test/tests/PlayerTest.cpp
        test/tests/PlayerTest.h

        application/compression/bit-rw/BitReader.cpp
        application/compression/bit-rw/BitWriter.cpp
        application/compression/tree/HNode.cpp
        application/compression/tree/HTree.cpp
        application/compression/decoding/Encoder.cpp
        application/compression/encoding/Decoder.cpp
        application/compression/FileCompressor.cpp

        application/game/Game.cpp
        application/game/Game.h

        application/game/game-state/GameState.cpp
        application/game/game-state/GameState.h

        application/game/GameTypes.cpp
        application/game/GameTypes.h

        application/game/player/Player.cpp
        application/game/player/Player.h

        application/game/visualization/Visualization.cpp
        application/game/visualization/Visualization.h
        application/game/visualization/ProgressBar.cpp
        application/game/visualization/ProgressBar.h

        application/App.cpp
        application/App.h

        application/main-menu/MainMenu.cpp
        application/main-menu/MainMenu.h
        application/play-menu/PlayMenu.cpp
        application/play-menu/PlayMenu.h

        util/Util.cpp
        util/Util.h
        util/IVec2.h
        test/tests/CompressionTest.cpp
        test/tests/CompressionTest.h
)

target_include_directories(asp_projekat PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
