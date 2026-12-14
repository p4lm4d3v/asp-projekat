#pragma once
#include <cstdint>

#include "../GameTypes.h"
#include "lcg/LCG.h"
#include "util/IVec2.h"

class Player {
    IVec2 pos;
    uint64_t coins;
    bool active;
    PlayerAction prev_action;
    LCG rng;

public:
    explicit Player(const uint64_t seed)
        : pos(IVec2(0, 0)),
          coins(0),
          active(true),
          prev_action(PlayerAction::Stay),
          rng(seed) {
    };

    [[nodiscard]] IVec2 get_pos() const { return pos; };
    [[nodiscard]] bool is_active() const { return active; };
    [[nodiscard]] PlayerAction get_prev_action() const { return prev_action; };
    [[nodiscard]] uint64_t get_coins() const { return coins; };

    void set_x(const uint64_t x) { pos.x = x; };
    void set_y(const uint64_t y) { pos.y = y; };
    void set_pos(const IVec2 new_pos) { pos = new_pos; };
    void set_coins(const uint64_t new_coins) { coins = new_coins; };
    void set_active(const bool is_act) { active = is_act; };
    void set_seed(const uint64_t new_seed) { rng.set_state(new_seed); };

    void move_up() { pos.y--; };
    void move_down() { pos.y++; };
    void move_right() { pos.x++; };
    void move_left() { pos.x--; };

    void record_action(const PlayerAction& action);

    void add_coin();

    PlayerAction generate_action(const GameProbabilities& probabilities);
};
