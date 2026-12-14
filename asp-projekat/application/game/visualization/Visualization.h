#pragma once

#include "application/game/Game.h"
#include "../player/Player.h"

#include "ProgressBar.h"

class Visualization {
    Player player_;
    ProgressBar progress_bar;
    GameParams params_;
    Game *game_;

    void display_map() const;

public:
    Visualization()
        : player_(0),
          params_(),
          game_(nullptr) {
    }

    void reset(const GameParams &params, Game *game);

    void run(const GameParams &params, Game *game);
};
