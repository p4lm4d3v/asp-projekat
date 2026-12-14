#include "Game.h"

#include <iostream>

#include "util/Util.h"
#include <cmath>
using std::cout, std::endl;

const GameState * Game::get_state() const {
    return &state;
}

const GameParams& Game::get_params() const {
    return params_;
}

void Game::set_params(const GameParams &params) {
    // Initialize the params of the Game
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

void Game::increment_action_count(const PlayerAction &action) {
    switch (action) {
        case PlayerAction::Up: {
            state.increment_up_action();
            break;
        }
        case PlayerAction::Down: {
            state.increment_down_action();
            break;
        }
        case PlayerAction::Right: {
            state.increment_right_action();
            break;
        }
        case PlayerAction::Left: {
            state.increment_left_action();
            break;
        }
        case PlayerAction::Stay: {
            state.increment_stay_action();
            break;
        }
    }
}

bool Game::is_movement_possible(const PlayerAction &action) {
    const auto [px, py] = state.get_player().get_pos();
    switch (action) {
        case PlayerAction::Up: return py > 0;
        case PlayerAction::Down: return py < params_.size - 1;
        case PlayerAction::Right: return px < params_.size - 1;
        case PlayerAction::Left: return px > 0;
        default: return false;
    }
}

void Game::move_player(const PlayerAction &action) {
    Player &player = state.get_player();
    switch (action) {
        case PlayerAction::Up:
            player.move_up();
            break;
        case PlayerAction::Down:
            player.move_down();
            break;
        case PlayerAction::Right:
            player.move_right();
            break;
        case PlayerAction::Left:
            player.move_left();
            break;
        default:
            break;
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
    state.disable_coin_exists();
}

void Game::spawn_coin() {
    state.spawn_coin(params_.size);
}

void Game::simulate_frame(const uint64_t frame) {
    // 1. Generate the player's action
    const PlayerAction action = generate_player_action();

    // 2. Store the action, and update action counts
    store_action(action, frame);
    increment_action_count(action);

    // 3. Move the player, if possible

    if (is_movement_possible(action))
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

void Game::print_summary() {
    cout << "\n" << "============ STATISTIKA  SIMULACIJE ============" << "\n\n" << endl;

    const IVec2 player_pos = state.get_player().get_pos();
    const ActionStats action_stats = state.get_action_stats();
    const uint64_t played_frames = action_stats.stay_count
                                   + action_stats.up_count + action_stats.down_count
                                   + action_stats.right_count + action_stats.left_count;
    cout << "Informacije o partiji: " << "\n"
            << "\tDimenzija table " << params_.size << "x" << params_.size << "." << "\n"
            // << "\tOcekivan broj odigranih frejmova je " << params_.frame_count << "." << "\n"
            << "\tUkupan broj odigranih frejmova je " << played_frames << "." << "\n\n"
            << "\tVer. ponavljanja akcije (p): " << params_.probabilities.activation_probability << "." <<
            "\n"
            << "\tVer. deaktivacije (a): " << params_.probabilities.deactivation_probability << "." << "\n"
            << "\tVer. akcije (b): " << params_.probabilities.repeat_action_probability << "." << "\n\n"
            << "\tPocetni frejm je frejm " << params_.starting_frame << "." << "\n"
            << "\tKranji frejm je frejm " << params_.ending_frame << "." << "\n"
            << endl;

    const uint64_t coin_count = state.get_player().get_coins();
    const char *player_active_str = state.get_player().is_active() ? "je" : "nije";
    cout << "Stanje igraca: " << "\n"
            << "\tKonacna pozicija je (" << player_pos.x << ", " << player_pos.y << ")" << "." << "\n"
            << "\tBroj sakupljenih novcica je " << coin_count << "." << "\n"
            << "\tIgrac " << player_active_str << " aktivan." << "\n"
            << endl;

    const char *coin_exists_str = state.does_coin_exist() ? "" : "ne ";
    const IVec2 coin_pos = state.get_coin();
    cout << "Stanje novcica: " << "\n"
            << "\tNovcic " << coin_exists_str << "postoji." << endl;
    if (state.does_coin_exist())
        cout << "\tPozicija novcica je (" << coin_pos.x << ", " << coin_pos.y << ")" << "." << endl;
    cout << endl;

    cout << "Statistika akcija: " << "\n"
            << "\tBroj izvrsenih 'gore'   akcija je " << action_stats.up_count << "\n"
            << "\tBroj izvrsenih 'dole'   akcija je " << action_stats.down_count << "\n"
            << "\tBroj izvrsenih 'levo'   akcija je " << action_stats.left_count << "\n"
            << "\tBroj izvrsenih 'desno'  akcija je " << action_stats.right_count << "\n"
            << "\tBroj izvrsenih 'ostani' akcija je " << action_stats.stay_count << "\n"
            << endl;
}
