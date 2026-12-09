#include <filesystem>
#include <iostream>

#include "application/App.h"
#include "application/main-menu/MainMenu.h"
#include "application/play-menu/PlayMenu.h"
#include "util/Util.h"

using std::cout, std::endl, std::cin;

#include "test/Tests.h"


int main() {
    Tests::run();
    cout << endl;

    // App::start();
    // App::run();

    return 0;
}
