#include "Game.h"

#include <iostream>
#include "util/Util.h"

using std::cout, std::endl;

const GameState *Game::get_state() const {
    return &state;
}

const GameParams &Game::get_params() const {
    return params_;
}

void Game::set_params(const GameParams &params) {
    this->params_ = params;
    state.init_player_pos(params.size);
    state.init_actions(params.frame_count);
    state.reset_action_stats();
    state.set_coin_exists(false);
    state.set_coin({0, 0});
    state.set_game_rng_state(params.game_generator_seed);
    state.get_player().set_coins(0);
    state.get_player().set_active(true);
    state.get_player().record_action(PlayerAction::Stay);
    state.get_player().set_seed(params.player_generator_seed);
}

PlayerAction Game::generate_player_action() {
    return state.get_player().generate_action(params_.probabilities);
}

void Game::store_action(const PlayerAction &action, const uint64_t frame) {
    state.get_player().record_action(action);
    state.record_action(action, frame);
}

void Game::increment_action_count(const PlayerAction &action) {
    switch (action) {
        case PlayerAction::Up: state.increment_up_action();
            break;
        case PlayerAction::Down: state.increment_down_action();
            break;
        case PlayerAction::Right: state.increment_right_action();
            break;
        case PlayerAction::Left: state.increment_left_action();
            break;
        case PlayerAction::Stay: state.increment_stay_action();
            break;
    }
}

bool Game::is_movement_possible(const PlayerAction &action) const {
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

bool Game::is_player_on_coin() const {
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

void Game::apply_loaded_action(const PlayerAction action, const uint64_t frame) {
    store_action(action, frame);
    increment_action_count(action);

    if (is_movement_possible(action))
        move_player(action);

    collect_coin();
    spawn_coin();
}

void Game::simulate_frame(const uint64_t frame) {
    const PlayerAction action = generate_player_action();
    apply_loaded_action(action, frame);
}

void Game::simulate() {
    const uint64_t frame_count = this->params_.frame_count;
    for (uint64_t frame = 1; frame <= frame_count; ++frame) {
        this->simulate_frame(frame);
    }
}

void Game::clear_keyframes() {
    delete[] keyframes_;
    keyframes_ = nullptr;
    keyframe_count_ = 0;
    keyframe_capacity_ = 0;
}

void Game::push_keyframe(const Keyframe &kf) {
    if (keyframe_count_ == keyframe_capacity_) {
        const uint64_t new_cap = keyframe_capacity_ == 0 ? 16 : keyframe_capacity_ * 2;
        auto *new_arr = new Keyframe[new_cap];
        for (uint64_t i = 0; i < keyframe_count_; ++i) {
            new_arr[i] = keyframes_[i];
        }
        delete[] keyframes_;
        keyframes_ = new_arr;
        keyframe_capacity_ = new_cap;
    }
    keyframes_[keyframe_count_++] = kf;
}

Keyframe Game::capture_keyframe(const uint64_t frame) const {
    Keyframe kf{};
    kf.frame = frame;
    kf.player_pos = state.get_player().get_pos();
    kf.coins = state.get_player().get_coins();
    kf.coin_exists = state.does_coin_exist();
    kf.coin_pos = state.get_coin();
    kf.game_rng_state = state.get_game_rng_state();
    kf.last_action = state.get_player().get_prev_action();
    return kf;
}

bool Game::should_record_keyframe(
    const uint64_t frame,
    const PlayerAction current_action,
    const PlayerAction prev_action
) const {
    if (frame == 0) return true;
    if (keyframe_policy_ == 0) {
        return keyframe_period_ > 0 && (frame % keyframe_period_ == 0);
    }
    if (keyframe_policy_ == 1) {
        return current_action != prev_action;
    }
    return false;
}

void Game::replay_and_index(const char *loaded_actions, const int policy, const uint64_t period_T) {
    set_params(params_);
    clear_keyframes();
    keyframe_policy_ = policy;
    keyframe_period_ = period_T;

    push_keyframe(capture_keyframe(0));

    auto prev_action = PlayerAction::Stay;
    for (uint64_t frame = 1; frame <= params_.frame_count; ++frame) {
        const PlayerAction action = char_to_action(loaded_actions[frame - 1]);
        apply_loaded_action(action, frame);

        if (should_record_keyframe(frame, action, prev_action)) {
            push_keyframe(capture_keyframe(frame));
        }
        prev_action = action;
    }
}

uint64_t Game::ternary_search_keyframe(const uint64_t target_frame, uint64_t &comparisons) const {
    comparisons = 0;
    if (keyframe_count_ == 0) return 0;

    uint64_t left = 0;
    uint64_t right = keyframe_count_ - 1;
    uint64_t best_idx = 0;

    while (left <= right) {
        const uint64_t third = (right - left) / 3;
        const uint64_t mid1 = left + third;
        const uint64_t mid2 = right - third;

        ++comparisons;
        if (keyframes_[mid1].frame <= target_frame) {
            best_idx = mid1;
            ++comparisons;
            if (keyframes_[mid2].frame <= target_frame) {
                best_idx = mid2;
                left = mid2 + 1;
            } else {
                left = mid1 + 1;
                if (mid2 == 0) break;
                right = mid2 - 1;
            }
        } else {
            if (mid1 == 0) break;
            right = mid1 - 1;
        }
    }

    return best_idx;
}

uint64_t Game::sequential_search_keyframe(const uint64_t target_frame, uint64_t &comparisons) const {
    comparisons = 0;
    if (keyframe_count_ == 0) return 0;

    uint64_t best_idx = 0;
    for (uint64_t i = 0; i < keyframe_count_; ++i) {
        ++comparisons;
        if (keyframes_[i].frame <= target_frame) {
            best_idx = i;
        } else {
            break;
        }
    }
    return best_idx;
}

void Game::rewind_and_verify(const uint64_t target_frame) const {
    if (!has_keyframes() || target_frame > params_.frame_count) return;

    uint64_t comparisons = 0;
    const uint64_t idx = ternary_search_keyframe(target_frame, comparisons);
    const Keyframe &kf = keyframes_[idx];

    Game fast_game(params_.player_generator_seed, params_.game_generator_seed);
    fast_game.params_ = params_;
    fast_game.state.init_actions(params_.frame_count);
    fast_game.state.get_player().set_pos(kf.player_pos);
    fast_game.state.get_player().set_coins(kf.coins);
    fast_game.state.get_player().record_action(kf.last_action);
    fast_game.state.set_coin(kf.coin_pos);
    fast_game.state.set_coin_exists(kf.coin_exists);
    fast_game.state.set_game_rng_state(kf.game_rng_state);

    const char *all_actions = state.get_actions();
    uint64_t fast_simulated_frames = 0;
    for (uint64_t f = kf.frame + 1; f <= target_frame; ++f) {
        fast_game.apply_loaded_action(char_to_action(all_actions[f - 1]), f);
        ++fast_simulated_frames;
    }

    Game ref_game(params_.player_generator_seed, params_.game_generator_seed);
    ref_game.set_params(params_);
    uint64_t ref_simulated_frames = 0;
    for (uint64_t f = 1; f <= target_frame; ++f) {
        ref_game.apply_loaded_action(char_to_action(all_actions[f - 1]), f);
        ++ref_simulated_frames;
    }

    const auto f_pos = fast_game.get_state()->get_player().get_pos();
    const auto r_pos = ref_game.get_state()->get_player().get_pos();
    const bool pos_match = (f_pos.x == r_pos.x && f_pos.y == r_pos.y);
    const bool coins_match = (fast_game.get_state()->get_player().get_coins() == ref_game.get_state()->get_player().
                              get_coins());
    const bool coin_exists_match = (fast_game.get_state()->does_coin_exist() == ref_game.get_state()->
                                    does_coin_exist());
    const auto f_coin = fast_game.get_state()->get_coin();
    const auto r_coin = ref_game.get_state()->get_coin();
    const bool coin_pos_match = (!fast_game.get_state()->does_coin_exist()) || (
                                    f_coin.x == r_coin.x && f_coin.y == r_coin.y);
    const bool rng_match = (fast_game.get_state()->get_game_rng_state() == ref_game.get_state()->get_game_rng_state());

    const bool all_match = pos_match && coins_match && coin_exists_match && coin_pos_match && rng_match;

    cout << "\n==================================================\n\n";
    cout << "Ciljni frejm: " << target_frame << "\n"
            << "Pronadjeni kljucni snimak: indeks " << idx << " (frejm " << kf.frame << ")\n"
            << "Broj poredjenja (ternarna pretraga): " << comparisons << "\n"
            << "Broj dosimuliranih frejmova (iz snimka): " << fast_simulated_frames << "\n"
            << "Broj odigranih frejmova (od nule): " << ref_simulated_frames << "\n\n";

    cout << "Stanje na frejmu " << target_frame << ":\n"
            << "\tPozicija igraca: (" << f_pos.x << ", " << f_pos.y << ")\n"
            << "\tPoeni: " << fast_game.get_state()->get_player().get_coins() << "\n"
            << "\tNovcic: " << (fast_game.get_state()->does_coin_exist() ? "postoji" : "ne postoji");
    if (fast_game.get_state()->does_coin_exist()) {
        cout << " na (" << f_coin.x << ", " << f_coin.y << ")";
    }
    cout << "\n\tStanje LKG generatora igre: " << fast_game.get_state()->get_game_rng_state() << "\n\n";

    if (all_match) {
        Util::print_green("Provera podudarnosti stanja: USPESNA (stanja su identicna)!");
    } else {
        Util::print_red("Provera podudarnosti stanja: NEUSPESNA (stanja se razlikuju)!");
    }
    cout << "\n==================================================\n\n";
}

void Game::continue_from_frame(
    const uint64_t target_frame,
    const uint64_t new_player_seed,
    const uint64_t extra_frames
) {
    if (!has_keyframes() || target_frame > params_.frame_count) return;

    uint64_t comparisons = 0;
    const uint64_t idx = ternary_search_keyframe(target_frame, comparisons);
    const Keyframe &kf = keyframes_[idx];

    state.get_player().set_pos(kf.player_pos);
    state.get_player().set_coins(kf.coins);
    state.get_player().record_action(kf.last_action);
    state.set_coin(kf.coin_pos);
    state.set_coin_exists(kf.coin_exists);
    state.set_game_rng_state(kf.game_rng_state);

    const char *old_actions = state.get_actions();
    for (uint64_t f = 1; f <= target_frame; ++f) {
        apply_loaded_action(char_to_action(old_actions[f - 1]), f);
    }

    uint64_t new_kf_count = 0;
    while (new_kf_count < keyframe_count_ && keyframes_[new_kf_count].frame <= target_frame) {
        ++new_kf_count;
    }
    keyframe_count_ = new_kf_count;

    const uint64_t new_total_frames = target_frame + extra_frames;
    state.resize_actions(target_frame, new_total_frames);

    state.reset_action_stats();
    const char *actions_buf = state.get_actions();
    for (uint64_t f = 1; f <= target_frame; ++f) {
        increment_action_count(char_to_action(actions_buf[f - 1]));
    }

    PlayerAction prev_action = target_frame > 0
                                   ? char_to_action(actions_buf[target_frame - 1])
                                   : PlayerAction::Stay;
    state.get_player().set_active(true);
    state.get_player().record_action(prev_action);
    state.get_player().set_seed(new_player_seed);

    params_.player_generator_seed = new_player_seed;
    params_.frame_count = new_total_frames;

    for (uint64_t f = target_frame + 1; f <= new_total_frames; ++f) {
        simulate_frame(f);
        const PlayerAction current_action = char_to_action(state.get_actions()[f - 1]);
        if (should_record_keyframe(f, current_action, prev_action)) {
            push_keyframe(capture_keyframe(f));
        }
        prev_action = current_action;
    }
}

void Game::print_summary() const {
    cout << "\n==================================================\n\n" << endl;

    const IVec2 player_pos = state.get_player().get_pos();
    const ActionStats action_stats = state.get_action_stats();
    const uint64_t played_frames = action_stats.stay_count
                                   + action_stats.up_count + action_stats.down_count
                                   + action_stats.right_count + action_stats.left_count;
    cout << "Informacije o partiji: \n"
            << "\tDimenzija table " << params_.size << "x" << params_.size << ".\n"
            << "\tUkupan broj odigranih frejmova je " << played_frames << ".\n\n"
            << "\tVer. ponavljanja akcije (p): " << params_.probabilities.repeat_action_probability << ".\n"
            << "\tVer. deaktivacije (a): " << params_.probabilities.deactivation_probability << ".\n"
            << "\tVer. aktivacije (b): " << params_.probabilities.activation_probability << ".\n\n"
            << "\tPocetni frejm je frejm " << params_.starting_frame << ".\n"
            << "\tKrajnji frejm je frejm " << params_.ending_frame << ".\n"
            << endl;

    const uint64_t coin_count = state.get_player().get_coins();
    const char *player_active_str = state.get_player().is_active() ? "je" : "nije";
    cout << "Stanje igraca: \n"
            << "\tKonacna pozicija je (" << player_pos.x << ", " << player_pos.y << ").\n"
            << "\tBroj sakupljenih novcica je " << coin_count << ".\n"
            << "\tIgrac " << player_active_str << " aktivan.\n"
            << endl;

    const char *coin_exists_str = state.does_coin_exist() ? "" : "ne ";
    const IVec2 coin_pos = state.get_coin();
    cout << "Stanje novcica: \n"
            << "\tNovcic " << coin_exists_str << "postoji." << endl;
    if (state.does_coin_exist())
        cout << "\tPozicija novcica je (" << coin_pos.x << ", " << coin_pos.y << ")." << endl;
    cout << "\tTrenutno stanje generatora igre: " << state.get_game_rng_state() << "." << endl;
    cout << endl;

    cout << "Statistika akcija: \n"
            << "\tBroj izvrsenih 'gore'   akcija je " << action_stats.up_count << "\n"
            << "\tBroj izvrsenih 'dole'   akcija je " << action_stats.down_count << "\n"
            << "\tBroj izvrsenih 'levo'   akcija je " << action_stats.left_count << "\n"
            << "\tBroj izvrsenih 'desno'  akcija je " << action_stats.right_count << "\n"
            << "\tBroj izvrsenih 'ostani' akcija je " << action_stats.stay_count << "\n"
            << endl;

    const char *actions_buf = state.get_actions();
    if (actions_buf != nullptr && params_.frame_count > 0 &&
        params_.starting_frame >= 1 && params_.ending_frame >= params_.starting_frame &&
        params_.ending_frame <= params_.frame_count) {
        cout << "Niz akcija [" << params_.starting_frame << ", " << params_.ending_frame << "]: ";
        for (uint64_t f = params_.starting_frame; f <= params_.ending_frame; ++f) {
            cout << actions_buf[f - 1];
        }
        cout << "\n" << endl;
    }
}
