#pragma once

#include <cstdint>

#include "Player.h"
#include "lcg/LCG.h"

class GameState {
    Player player;
    LCG game_rng;
    Coin coin;
    bool coin_exists;
    char *actions;


public:
    GameState(const uint64_t player_seed, const uint64_t game_seed)
        : player(player_seed), game_rng(game_seed), coin(IVec2(0, 0)),
          coin_exists(false),
          actions(nullptr) {
    };

    GameState(const GameState &state) = delete;

    ~GameState() {
        delete[] actions;
    }

    Player &get_player();

    Coin get_coin() const;

    bool does_coin_exist() const;

    void init_player_pos(uint64_t size);

    void init_actions(uint64_t frame_count);

    IVec2 generate_coin_pos(uint64_t size);

    void spawn_coin(uint64_t size);

    void record_action(const PlayerAction &action, uint64_t frame);

    void remove_coin();

};
