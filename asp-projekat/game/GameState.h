#pragma once

#include "Player.h"
#include "../util/types.h"

typedef unsigned int uint;

class GameState {
    unsigned int size;
    unsigned int frame_count;
    Player* player;
    Coin** coins;
public:
    GameState(const int size, const int frame_count = 0)
        : size(size),
          frame_count(frame_count) {
        player = new Player();
        const int mid = size / 2;
        player->set_x(mid);
        player->set_y(mid);
    }
};
