#pragma once

#include <cstdint>

#include "Player.h"
#include "lcg/LCG.h"

class GameState {
    Player player;
    LCG game_rng;

public:
    GameState(const uint64_t player_seed, const uint64_t game_seed)
        : player(player_seed), game_rng(game_seed) {
    };

    Player &get_player();

    void init_player_pos(uint64_t size);
};
