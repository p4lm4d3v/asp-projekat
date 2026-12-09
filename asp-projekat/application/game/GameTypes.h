#pragma once

struct GameProbabilities {
    double repeat_action_probability;
    double deactivation_probability;
    double activation_probability;
};

struct PlayerThresholds {
    static constexpr double STAY = 0.4;
    static constexpr double LEFT = 0.55;
    static constexpr double RIGHT = 0.7;
    static constexpr double UP = 0.85;
    static constexpr double DOWN = 0.85;
};

enum class PlayerAction {
    Up, Down, Right, Left, Stay,
};