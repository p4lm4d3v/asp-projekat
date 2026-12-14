// ReSharper disable CppTooWideScopeInitStatement
#include "GameState.h"

#include <iostream>
using std::cout, std::endl;


Player &GameState::get_player() {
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

void GameState::init_actions(uint64_t frame_count) {
    // Release and delete old actions if they exist
    delete[] actions;
    // and then initialize the new array
    actions = new char[frame_count];
}

Coin GameState::generate_coin_pos(const uint64_t size) {
    const uint64_t y = game_rng.next_range(0, size - 1);
    const uint64_t x = game_rng.next_range(0, size - 1);
    return {x, y};
}

void GameState::spawn_coin(const uint64_t size) {
    if (coin_exists) return;

    const double spawn_coin_roll = game_rng.next_double();
    if (spawn_coin_roll >= SPAWN_COIN_THRESHOLD) return;

    coin = generate_coin_pos(size);
    coin_exists = true;
}

// ReSharper disable once CppMemberFunctionMayBeConst
void GameState::record_action(const PlayerAction &action, const uint64_t frame) {
    actions[frame - 1] = action_to_char(action);
}

void GameState::disable_coin_exists() {
    coin_exists = false;
}
