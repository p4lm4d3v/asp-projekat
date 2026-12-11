#include "App.h"

#include <iostream>
#include <limits>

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

                Util::pause_console("Simulacija je gotova! \n Kliknite bilo koje dugme da nastavite...");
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
            case MainMenuOption::None:
                break;
        }
        Util::clear_console();
        delete game;
    }

    cout << "Hvala sto ste koristili ASP - IGRICU, trade mark pending!" << endl;
}
