#pragma once

#include <cstdint>

#include "../player/Player.h"
#include "../GameTypes.h"
#include "lcg/LCG.h"
#include "util/IVec2.h"

enum class PlayerAction;

class GameState {
    Player player;
    LCG game_rng;
    Coin coin;
    bool coin_exists;
    char *actions;
    ActionStats action_stats;

public:
    GameState(const uint64_t player_seed, const uint64_t game_seed)
        : player(player_seed), game_rng(game_seed), coin(IVec2(0, 0)),
          coin_exists(false),
          actions(nullptr),
          // Initialized with the default constructor. All values set to 0.
          action_stats() {
    };

    GameState(const GameState &state) = delete;

    ~GameState() {
        delete[] actions;
    }

    Player &get_player();

    [[nodiscard]] Coin get_coin() const;

    [[nodiscard]] bool does_coin_exist() const;

    [[nodiscard]] char* get_actions() const { return actions; }
    [[nodiscard]] ActionStats get_action_stats() const;

    void increment_up_action();
    void increment_down_action();
    void increment_left_action();
    void increment_right_action();
    void increment_stay_action();

    void init_player_pos(uint64_t size);

    void init_actions(uint64_t frame_count);

    IVec2 generate_coin_pos(uint64_t size);

    void spawn_coin(uint64_t size);

    void record_action(const PlayerAction &action, uint64_t frame);

    void disable_coin_exists();
};
