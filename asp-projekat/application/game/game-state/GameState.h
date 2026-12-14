#pragma once

#include <cstdint>

#include "../player/Player.h"
#include "../GameTypes.h"
#include "lcg/LCG.h"
#include "util/IVec2.h"

class GameState {
    Player player;
    LCG game_rng;
    Coin coin;
    bool coin_exists;
    char *actions;
    uint64_t actions_capacity;
    ActionStats action_stats;

public:
    GameState(const uint64_t player_seed, const uint64_t game_seed)
        : player(player_seed), game_rng(game_seed), coin(IVec2(0, 0)),
          coin_exists(false),
          actions(nullptr),
          actions_capacity(0),
          action_stats() {
    };

    GameState(const GameState &state) = delete;
    GameState &operator=(const GameState &state) = delete;

    ~GameState() {
        delete[] actions;
    }

    Player &get_player();
    const Player &get_player() const;

    [[nodiscard]] Coin get_coin() const;
    [[nodiscard]] bool does_coin_exist() const;
    [[nodiscard]] uint64_t get_game_rng_state() const { return game_rng.get_state(); }

    void set_coin(const Coin new_coin) { coin = new_coin; }
    void set_coin_exists(const bool exists) { coin_exists = exists; }
    void set_game_rng_state(const uint64_t rng_state) { game_rng.set_state(rng_state); }

    [[nodiscard]] char* get_actions() const { return actions; }
    [[nodiscard]] ActionStats get_action_stats() const;

    void reset_action_stats();
    void increment_up_action();
    void increment_down_action();
    void increment_left_action();
    void increment_right_action();
    void increment_stay_action();

    void init_player_pos(uint64_t size);
    void init_actions(uint64_t frame_count);
    void resize_actions(uint64_t old_count, uint64_t new_count);

    IVec2 generate_coin_pos(uint64_t size);
    void spawn_coin(uint64_t size);

    void record_action(const PlayerAction &action, uint64_t frame) const;
    void disable_coin_exists();
};
