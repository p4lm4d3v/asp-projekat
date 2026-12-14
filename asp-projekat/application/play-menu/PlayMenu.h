#pragma once

#include <iostream>
#include "../game/Game.h"
using std::cout, std::endl;

enum class PlayMenuOption {
    Exit = 0,
    ConsoleInput = 1,
    FileInput = 2,
};

class PlayMenu {
public:
    // Prints the header text for the PlayMenu
    static void print();

    // Gets the needed input from the user to start a new game
    static GameParams get_input();
};
