#pragma once
#include <cstdint>
#include "util/IVec2.h"

using Coin = IVec2;

constexpr double SPAWN_COIN_THRESHOLD = 0.05;

struct GameProbabilities {
    double repeat_action_probability;
    double deactivation_probability;
    double activation_probability;
};

struct PlayerThresholds {
    static constexpr double STAY = 0.4;
    static constexpr double LEFT = 0.55;
    static constexpr double RIGHT = 0.7;
    static constexpr double UP = 0.85;
    static constexpr double DOWN = 0.85;
};

struct ActionStats {
    uint64_t up_count;
    uint64_t down_count;
    uint64_t left_count;
    uint64_t right_count;
    uint64_t stay_count;

    ActionStats() = default;
};

enum class PlayerAction {
    Up, Down, Right, Left, Stay,
};

struct Keyframe {
    uint64_t frame;
    IVec2 player_pos;
    uint64_t coins;
    bool coin_exists;
    Coin coin_pos;
    uint64_t game_rng_state;
    PlayerAction last_action;
};

char action_to_char(const PlayerAction& action);
PlayerAction char_to_action(char c);
