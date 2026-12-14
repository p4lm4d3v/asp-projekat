#include "PlayerTest.h"

#include <cassert>
#include <iostream>

#include "../../application/game/player/Player.h"
#include "util/Util.h"
using std::cout, std::endl;

using std::cout;
using std::endl;

namespace {
    void record_action(Player &player, const PlayerAction action) {
        player.record_action(action);
    }

    void deactivate_player(Player &player) {
        GameProbabilities probabilities{};
        probabilities.deactivation_probability = 1.0;

        player.generate_action(probabilities);
        assert(!player.is_active());
    }

    PlayerAction generate_with_seed(const uint64_t seed) {
        Player player{seed};

        GameProbabilities probabilities{};
        probabilities.deactivation_probability = 0.0;
        probabilities.repeat_action_probability = 0.0;

        return player.generate_action(probabilities);
    }
}

void PlayerTest::run() const {
    cout << "Running " << this->count << " tests inside of PlayerTest..." << endl;

    initial_state();

    activation();
    no_activation();
    deactivation();
    no_deactivation();

    generate_stay();
    generate_left();
    generate_right();
    generate_up();
    generate_down();

    repeat_previous_action();

    record_actions();

    Util::print_green(" + All tests inside of PlayerTest passed...");
}

// Initial state
void PlayerTest::initial_state() {
    const Player player{1234};

    assert(player.get_pos().x == 0);
    assert(player.get_pos().y == 0);
    assert(player.get_coins() == 0);
    assert(player.is_active());
    assert(player.get_prev_action() == PlayerAction::Stay);
}

// Activation// Activation
void PlayerTest::activation() {
    Player player{1234};
    deactivate_player(player);

    GameProbabilities probabilities{};
    probabilities.activation_probability = 1.0;

    player.generate_action(probabilities);
    assert(player.is_active());
}

// No activation
void PlayerTest::no_activation() {
    Player player{1234};
    deactivate_player(player);

    GameProbabilities probabilities{};
    probabilities.activation_probability = 0.0;

    player.generate_action(probabilities);
    assert(!player.is_active());
}

// Deactivation
void PlayerTest::deactivation() {
    Player player{1234};

    GameProbabilities probabilities{};
    probabilities.deactivation_probability = 1.0;

    player.generate_action(probabilities);
    assert(!player.is_active());
}

// No deactivation
void PlayerTest::no_deactivation() {
    Player player{1234};

    GameProbabilities probabilities{};
    probabilities.deactivation_probability = 0.0;

    player.generate_action(probabilities);
    assert(player.is_active());
}

// Action generation
// Action generation
void PlayerTest::generate_stay() {
    assert(generate_with_seed(1) == PlayerAction::Stay);
}

void PlayerTest::generate_left() {
    assert(generate_with_seed(25) == PlayerAction::Left);
}

void PlayerTest::generate_right() {
    assert(generate_with_seed(64) == PlayerAction::Right);
}

void PlayerTest::generate_up() {
    assert(generate_with_seed(103) == PlayerAction::Up);
}

void PlayerTest::generate_down() {
    assert(generate_with_seed(143) == PlayerAction::Down);
}

// Repeating
void PlayerTest::repeat_previous_action() {
    Player player{1234};

    GameProbabilities probabilities{};
    probabilities.deactivation_probability = 0.0;
    probabilities.repeat_action_probability = 1.0;

    constexpr auto previous_action = PlayerAction::Left;
    record_action(player, previous_action);

    const PlayerAction generated = player.generate_action(probabilities);
    assert(generated == previous_action);
}

// Recording
void PlayerTest::record_actions() {
    Player player{1234};

    constexpr PlayerAction actions[] = {
        PlayerAction::Stay,
        PlayerAction::Left,
        PlayerAction::Right,
        PlayerAction::Up,
        PlayerAction::Down
    };

    for (const PlayerAction action : actions) {
        record_action(player, action);
        assert(player.get_prev_action() == action);
    }
}
