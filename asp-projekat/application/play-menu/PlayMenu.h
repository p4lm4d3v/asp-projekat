#pragma once

#include <iostream>
#include "application/Game.h"
using std::cout, std::endl;

enum class PlayMenuOption {
    Exit = 0,
    ConsoleInput = 1,
    FileInput = 2,
};

class PlayMenu {
public:
    static void print();
    static GameParams get_input();
};
