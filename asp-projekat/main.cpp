#include <iostream>

#include "game/Game.h"

using std::cout, std::endl, std::cin;

#include "test/Tests.h"


int main() {
    Tests::run();
    cout << endl;

    Game game{};
    game.run();

    while (game.is_running()) {
        Game::print_menu();
        const InputChoice choice = Game::get_menu_input();
        switch (choice) {
            case InputChoice::Exit: game.stop();
                break;
            case InputChoice::Play: cout << "Play" << endl;
                break;
            case InputChoice::Save: cout << "Save" << endl;
                break;
            case InputChoice::Load: cout << "Load" << endl;
                break;
            case InputChoice::ContinueRewind: cout << "ContinueRewind" << endl;
                break;
            case InputChoice::Analyze: cout << "Analyze" << endl;
                break;
            case InputChoice::None: cout << "Error, try again." << endl;
        }

        if (choice != InputChoice::Exit && choice != InputChoice::None)
            Game::pause_console();
        Game::clear_console();
    }

    return 0;   
}
