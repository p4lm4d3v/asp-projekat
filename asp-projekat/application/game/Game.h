#pragma once
#include <cstdint>

#include "game-state/GameState.h"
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
    GameParams params_{};
    GameState state;

    PlayerAction generate_player_action();

    void store_action(const PlayerAction &action, uint64_t frame);

    void increment_action_count(const PlayerAction &action);

    bool is_movement_possible(const PlayerAction &action);

    void move_player(const PlayerAction &action);

    bool is_player_on_coin();

    void collect_coin();

    void spawn_coin();

    void simulate_frame(uint64_t frame);

public:

    Game(const uint64_t player_seed, const uint64_t game_seed)
        : state(player_seed, game_seed) {
    };

    Game(const Game &) = delete;

    Game &operator=(const Game &) = delete;

    ~Game() = default;

    const GameState *get_state() const;
    const GameParams& get_params() const;

    void set_params(const GameParams &params);

    void simulate();

    void print_summary();
};
