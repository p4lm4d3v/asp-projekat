#include "Game.h"

#include <iostream>
using std::cout, std::endl;

void Game::set_params(const GameParams &params) {
    this->params = params;
    state.init_player_pos(params.size);
}

PlayerAction Game::generate_player_action() {
    return state.get_player().generate_action(this->params.probabilities);
}

void Game::simulate_frame() {
    // 1. Generate the player's action
    const PlayerAction action = generate_player_action();

    // 2. Store the action
    // TODO: store_action(action);

    // 3. Move the player
    // TODO: move_player(action);

    // 4. Check for coin collection
    // TODO: check_coin_collection();

    // 5. Generate a new coin if necessary
    // TODO: spawn_coin_if_needed();
}

void Game::simulate() {
    const uint64_t frame_count = this->params.frame_count;
    for (auto frame = 1; frame <= frame_count; ++frame) {
        this->simulate_frame();
    }
}
