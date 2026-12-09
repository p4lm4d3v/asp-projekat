#pragma once
#include <cstdint>

#include "GameState.h"

struct GameParams {
    uint64_t size;
    uint64_t frame_count;
    uint64_t game_generator_seed;
    uint64_t player_generator_seed;
    double repeat_action_probability;
    double deactivation_probability;
    double action_probability;
    uint64_t starting_frame;
    uint64_t ending_frame;
};

class Game {
    GameParams _params{};
    GameState state{};

public:
    Game() {
        state.init_player_pos(_params.size);
    }

    ~Game() = default;

    void set_params(const GameParams& params);

    void simulate_frame();
    void simulate();
};
