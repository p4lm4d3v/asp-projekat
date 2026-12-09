#pragma once

#include <cstdint>

#include "Player.h"

typedef unsigned int uint;

class GameState {
    Player player{};
public:
    GameState() = default;
    void init_player_pos(uint64_t size);
};
