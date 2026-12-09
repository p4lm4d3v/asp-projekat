#pragma once
#include <cstdint>

#include "util/IVec2.h"

enum class PlayerAction {
    Up, Down, Right, Left, Stay,
};

class Player {
    IVec2 pos;
    unsigned int coins;
    bool is_active;
    PlayerAction action;

public:
    Player()
        : pos(IVec2(0,0)),
          coins(0),
          is_active(false),
          action(PlayerAction::Stay) {
    };

    IVec2 get_pos() const { return this->pos; };

    void set_x(const uint64_t x) { this->pos.x = x; };
    void set_y(const uint64_t y) { this->pos.y = y; };

    void move_up() { this->pos.y--; };
    void move_down() { this->pos.y++; };
    void move_right() { this->pos.x++; };
    void move_left() { this->pos.x--; };
};
