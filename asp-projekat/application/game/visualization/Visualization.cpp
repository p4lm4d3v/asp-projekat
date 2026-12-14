#include "Visualization.h"

#include <iostream>

#include "util/Util.h"
using std::cout, std::endl;

void Visualization::reset(const GameParams &params, Game *game) {
    params_ = params;
    game_ = game;
    player_.set_x(params.size / 2);
    player_.set_y(params.size / 2);
    progress_bar.reset();
}

void Visualization::display_map() const {
    const auto [px, py] = player_.get_pos();
    const auto *actions = game_->get_state()->get_actions();

    for (uint64_t i = 0; i < params_.size; ++i) {
        for (uint64_t j = 0; j < params_.size; ++j) {
            if (j == px && i == py)
                cout << "@ ";
            else
                cout << "_ ";
        }
        cout << endl;
    }
}

void Visualization::run(const GameParams &params, Game *game) {
    reset(params, game);

    for (uint64_t i = 0; i < params.frame_count; ++i) {
        // Move cursor to top-left for redraw (except last frame — clear whole screen)
        if (i != params.frame_count - 1)
            cout << "\033[H";
        else
            Util::clear_console();

        display_map();

        cout << endl;

        progress_bar.step(i, params.frame_count);
        progress_bar.print();

        cout << endl;

        // Simulate player movement from actions calculated by game
        if (game_ && i < params.frame_count) {
            // ReSharper disable once CppTooWideScope
            const char action = game_->get_state()->get_actions()[i];
            switch (action) {
                case 'U':
                    if (player_.get_pos().y > 0)
                        player_.move_up();
                    break;
                case 'D':
                    if (player_.get_pos().y < params_.size - 1)
                        player_.move_down();
                    break;
                case 'L':
                    if (player_.get_pos().x > 0)
                        player_.move_left();
                    break;
                case 'R':
                    if (player_.get_pos().x < params_.size - 1)
                        player_.move_right();
                    break;
                default:
                    break;
            }
        }
    }
}
