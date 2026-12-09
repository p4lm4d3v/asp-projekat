#include <filesystem>
#include <iostream>

#include "game/Game.h"
#include "game/main-menu/MainMenu.h"
#include "game/play-menu/PlayMenu.h"
#include "util/Util.h"

using std::cout, std::endl, std::cin;

#include "test/Tests.h"


int main() {
    Tests::run();
    cout << endl;

    Game::run();

    while (Game::is_running()) {
        MainMenu::print();
        const auto option = static_cast<MainMenuOption>(
            Util::take_numeric_input<int>("Izbor: ", 0, 5)
        );
        switch (option) {
            case MainMenuOption::Exit: {
                Game::stop();
                break;
            }
            case MainMenuOption::Play: {
                PlayMenu::print();
                try {
                    const GameParameters params = PlayMenu::get_input();
                    params.print();
                } catch (const std::runtime_error &e) {
                    Util::print_red(e.what());
                }

                Util::pause_console();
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
    }

    return 0;
}
