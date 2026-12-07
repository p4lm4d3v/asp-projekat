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
)

target_include_directories(asp_projekat PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})