#pragma once
#include <cstdint>

#include "GameState.h"
#include "GameTypes.h"

struct GameParams {
    uint64_t size;
    uint64_t frame_count;
    uint64_t game_generator_seed;
    uint64_t player_generator_seed;
    GameProbabilities probabilities;
    uint64_t starting_frame;
    uint64_t ending_frame;
};

class Game {
    GameParams params{};
    GameState state;

public:
    Game(const uint64_t player_seed, const uint64_t game_seed)
        : state(player_seed, game_seed) {
    };

    ~Game() = default;

    void set_params(const GameParams &params);

    PlayerAction generate_player_action();

    void simulate_frame();

    void simulate();
};
