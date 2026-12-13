#include "App.h"

#include <iostream>
#include <limits>
#include <ranges>

#include "game/Game.h"
#include "main-menu/MainMenu.h"
#include "play-menu/PlayMenu.h"
#include "util/Util.h"
using std::cout, std::endl, std::cin;

bool App::running = false;

bool App::is_running() {
    return App::running;
}

void App::start() {
    App::running = true;
}

void App::stop() {
    App::running = false;
}


void map(GameParams p, Player &player) {
    for (auto i = 0; i < p.size; ++i) {
        for (auto j = 0; j < p.size; ++j) {
            auto [x, y] = player.get_pos();
            cout << ((j == x && i == y) ? "@ " : "_ ");
        }
        cout << endl;
    }
};

void App::run() {
    while (App::is_running()) {
        Game *game = nullptr;

        MainMenu::print();
        const auto option = static_cast<MainMenuOption>(
            Util::take_numeric_input<int>("Izbor: ", 0, 5)
        );

        switch (option) {
            case MainMenuOption::Exit: {
                App::stop();
                break;
            }
            case MainMenuOption::Play: {
                PlayMenu::print();

                const GameParams params = PlayMenu::get_input();
                // ReSharper disable once CppDFAConstantConditions
                if (game == nullptr) {
                    game = new Game(params.player_generator_seed, params.game_generator_seed);
                }
                game->set_params(params);
                game->simulate();

                Util::clear_console();

                cout << endl;

                Player player{0};

                constexpr uint64_t MAX = 150;
                char progress[MAX + 1];

                for (uint64_t i = 0; i < params.frame_count; ++i) {
                    if (i != params.frame_count - 1)
                        cout << "\033[H";
                    else
                        Util::clear_console();

                    map(params, player);

                    const double progress_ratio =
                            static_cast<double>(i + 1) / static_cast<double>(params.frame_count);

                    const auto filled =
                            static_cast<uint64_t>(progress_ratio * MAX);

                    for (uint64_t j = 0; j < MAX; ++j) {
                        progress[j] = j < filled ? '#' : '.';
                    }

                    progress[MAX] = '\0';

                    const double percentage =
                            Util::percentage_of(i + 1, params.frame_count, 0);

                    cout << "\n[" << progress << "] "
                            << percentage << "%\n";

                    switch (game->state.actions[i]) {
                        case 'U':
                            if (player.get_pos().y > 0)
                                player.move_up();
                            break;

                        case 'D':
                            if (player.get_pos().y < params.size - 1)
                                player.move_down();
                            break;

                        case 'L':
                            if (player.get_pos().x > 0)
                                player.move_left();
                            break;

                        case 'R':
                            if (player.get_pos().x < params.size - 1)
                                player.move_right();
                            break;

                        default:
                            break;
                    }
                }
                game->print_summary();
                Util::pause_console("Simulacija je gotova!\nKliknite bilo koje dugme da nastavite...");
                break;
            }
            case MainMenuOption::Save: {
                cout << "Save" << endl;
                break;
            }
            case MainMenuOption::Load: {
                cout << "Load" << endl;
                break;
            }
            case MainMenuOption::ContinueRewind: {
                cout << "ContinueRewind" << endl;
                break;
            }
            case MainMenuOption::Analyze: {
                cout << "Analyze" << endl;
                break;
            }
            case MainMenuOption::None: {
                Util::clear_console();
                delete game;
                break;
            }
        }
        cout
                << "\n"
                << "Hvala sto ste koristili ASPATRON, trade mark pending!"
                << "\n"
                << endl;
    }
}
