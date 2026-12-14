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

    Keyframe *keyframes_;
    uint64_t keyframe_count_;
    uint64_t keyframe_capacity_;
    int keyframe_policy_;
    uint64_t keyframe_period_;

    PlayerAction generate_player_action();
    void store_action(const PlayerAction &action, uint64_t frame);
    void increment_action_count(const PlayerAction &action);
    bool is_movement_possible(const PlayerAction &action) const;
    void move_player(const PlayerAction &action);
    bool is_player_on_coin() const;
    void collect_coin();
    void spawn_coin();

    void simulate_frame(uint64_t frame);
    void apply_loaded_action(PlayerAction action, uint64_t frame);

    void clear_keyframes();
    void push_keyframe(const Keyframe &kf);
    Keyframe capture_keyframe(uint64_t frame) const;
    bool should_record_keyframe(uint64_t frame, PlayerAction current_action, PlayerAction prev_action) const;

public:
    Game(const uint64_t player_seed, const uint64_t game_seed)
        : state(player_seed, game_seed),
          keyframes_(nullptr),
          keyframe_count_(0),
          keyframe_capacity_(0),
          keyframe_policy_(-1),
          keyframe_period_(1) {
    };

    Game(const Game &) = delete;
    Game &operator=(const Game &) = delete;

    ~Game() {
        delete[] keyframes_;
    }

    const GameState *get_state() const;
    const GameParams &get_params() const;

    bool has_keyframes() const { return keyframes_ != nullptr && keyframe_count_ > 0; }
    uint64_t get_keyframe_count() const { return keyframe_count_; }
    const Keyframe *get_keyframes() const { return keyframes_; }
    int get_keyframe_policy() const { return keyframe_policy_; }
    uint64_t get_keyframe_period() const { return keyframe_period_; }

    void set_params(const GameParams &params);
    void simulate();
    void replay_and_index(const char *loaded_actions, int policy, uint64_t period_T);

    uint64_t ternary_search_keyframe(uint64_t target_frame, uint64_t &comparisons) const;
    uint64_t sequential_search_keyframe(uint64_t target_frame, uint64_t &comparisons) const;

    void rewind_and_verify(uint64_t target_frame) const;
    void continue_from_frame(uint64_t target_frame, uint64_t new_player_seed, uint64_t extra_frames);

    void print_summary() const;
};