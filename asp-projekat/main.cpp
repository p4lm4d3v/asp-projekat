#include <fstream>
#include <iostream>

#include "application/App.h"
#include "test/Tests.h"
using std::cout, std::endl, std::cin;

int main() {
    Tests::run();

    App::start();
    App::run();

    return 0;
}

