#include <fstream>
#include <iostream>

#include "application/App.h"
#include "application/game/Game.h"
#include "application/play-menu/PlayMenu.h"
#include "util/Util.h"
using std::cout, std::endl, std::cin;

#include "test/Tests.h"

int main() {
    // Tests::run();

    App::start();
    App::run();

    return 0;
}

