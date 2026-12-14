// ReSharper disable CppTooWideScopeInitStatement
#include <iostream>

#include "../Game.h"
using std::cout, std::endl;

void Player::record_action(const PlayerAction& action) {
    prev_action = action;
}

void Player::add_coin() {
    coins++;
}

PlayerAction Player::generate_action(const GameProbabilities &probabilities) {
    if (active) {
        const double deactivation_roll = rng.next_double();
        if (deactivation_roll < probabilities.deactivation_probability) {
            active = false;
            return PlayerAction::Stay;
        }

        const double repeat_action_roll = rng.next_double();
        if (repeat_action_roll < probabilities.repeat_action_probability)
            return this->prev_action;

        const double action_roll = rng.next_double();

        if (action_roll < PlayerThresholds::STAY)
            return PlayerAction::Stay;
        if (action_roll < PlayerThresholds::LEFT)
            return PlayerAction::Left;
        if (action_roll < PlayerThresholds::RIGHT)
            return PlayerAction::Right;
        if (action_roll < PlayerThresholds::UP)
            return PlayerAction::Up;

        return PlayerAction::Down;
    }

    const double activation_probability = rng.next_double();
    active = activation_probability < probabilities.activation_probability;
    return PlayerAction::Stay;
}
