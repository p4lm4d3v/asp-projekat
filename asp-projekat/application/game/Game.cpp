#include "Game.h"

#include <iostream>
using std::cout, std::endl;

void Game::set_params(const GameParams &params) {
    // Initialie the params of the Game
    this->params_ = params;

    // Initialize the player position to the middle of the board
    state.init_player_pos(params.size);

    state.init_actions(params.frame_count);
}

PlayerAction Game::generate_player_action() {
    return state.get_player().generate_action(params_.probabilities);
}

void Game::store_action(const PlayerAction &action, uint64_t frame) {
    // Record the current action as the previous inside the player
    state.get_player().record_action(action);

    // Record the current action into the actions buffer inside GameState
    state.record_action(action, frame);
}

bool Game::is_action_possible(const PlayerAction &action) {
    const auto &[px, py] = state.get_player().get_pos();
    switch (action) {
        case PlayerAction::Up: return py > 0;
        case PlayerAction::Down: return py < params_.size;
        case PlayerAction::Right: return px < params_.size;
        case PlayerAction::Left: return px > 0;
        default: return true;
    }
}

void Game::move_player(const PlayerAction &action) {
    Player &player = state.get_player();
    switch (action) {
        case PlayerAction::Up: player.move_up();
            break;
        case PlayerAction::Down: player.move_down();
            break;
        case PlayerAction::Right: player.move_right();
            break;
        case PlayerAction::Left: player.move_left();
            break;
        default: break;
    }
}

bool Game::is_player_on_coin() {
    if (!state.does_coin_exist()) return false;

    const auto [px, py] = state.get_player().get_pos();
    const auto [cx, cy] = state.get_coin();
    return px == cx && py == cy;
}

void Game::collect_coin() {
    if (!is_player_on_coin()) return;

    state.get_player().add_coin();
    state.remove_coin();
}

void Game::spawn_coin() {
    state.spawn_coin(params_.size);
}

void Game::simulate_frame(const uint64_t frame) {
    // 1. Generate the player's action
    const PlayerAction action = generate_player_action();

    // 2. Store the action
    store_action(action, frame);

    // 3. Move the player, if possible
    if (is_action_possible(action))
        move_player(action);

    // 4. Check for coin collection
    collect_coin();

    // 5. Generate a new coin if necessary
    spawn_coin();
}

void Game::simulate() {
    const uint64_t frame_count = this->params_.frame_count;
    for (auto frame = 1; frame <= frame_count; ++frame) {
        this->simulate_frame(frame);
    }
}
