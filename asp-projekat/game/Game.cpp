#include "Game.h"

#include <iostream>
#include <limits>

#include "util/Util.h"
using std::cout, std::endl, std::cin;

bool Game::running = false;

bool Game::is_running() {
    return Game::running;
}

void Game::run() {
    Game::running = true;
}

void Game::stop() {
    Game::running = false;
}
