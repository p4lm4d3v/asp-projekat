// ReSharper disable CppTooWideScopeInitStatement
#include "GameState.h"

#include <iostream>
using std::cout, std::endl;

Player &GameState::get_player() {
    return this->player;
}

const Player &GameState::get_player() const {
    return this->player;
}

Coin GameState::get_coin() const {
    return coin;
}

bool GameState::does_coin_exist() const {
    return coin_exists;
}

ActionStats GameState::get_action_stats() const {
    return action_stats;
}

void GameState::reset_action_stats() {
    action_stats = ActionStats{};
}

void GameState::increment_up_action() {
    action_stats.up_count++;
}

void GameState::increment_down_action() {
    action_stats.down_count++;
}

void GameState::increment_left_action() {
    action_stats.left_count++;
}

void GameState::increment_right_action() {
    action_stats.right_count++;
}

void GameState::increment_stay_action() {
    action_stats.stay_count++;
}

void GameState::init_player_pos(const uint64_t size) {
    this->player.set_x(size / 2);
    this->player.set_y(size / 2);
}

void GameState::init_actions(const uint64_t frame_count) {
    delete[] actions;
    actions = frame_count > 0 ? new char[frame_count] : nullptr;
    actions_capacity = frame_count;
}

void GameState::resize_actions(const uint64_t old_count, const uint64_t new_count) {
    char *new_actions = new_count > 0 ? new char[new_count] : nullptr;
    const uint64_t copy_count = old_count < new_count ? old_count : new_count;
    for (uint64_t i = 0; i < copy_count; ++i) {
        new_actions[i] = actions[i];
    }
    delete[] actions;
    actions = new_actions;
    actions_capacity = new_count;
}

Coin GameState::generate_coin_pos(const uint64_t size) {
    const uint64_t x = game_rng.next_range(0, size - 1);
    const uint64_t y = game_rng.next_range(0, size - 1);
    return {x, y};
}

void GameState::spawn_coin(const uint64_t size) {
    if (coin_exists) return;

    const double spawn_coin_roll = game_rng.next_double();
    if (spawn_coin_roll >= SPAWN_COIN_THRESHOLD) return;

    coin = generate_coin_pos(size);
    coin_exists = true;
}

void GameState::record_action(const PlayerAction &action, const uint64_t frame) const {
    actions[frame - 1] = action_to_char(action);
}

void GameState::disable_coin_exists() {
    coin_exists = false;
}
