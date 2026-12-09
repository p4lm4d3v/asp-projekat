

#include "GameState.h"

#include <iostream>
using std::cout, std::endl;


Player & GameState::get_player() {
    return this->player;
}

void GameState::init_player_pos(const uint64_t size) {
    this->player.set_x(size / 2);
    this->player.set_y(size / 2);
}



