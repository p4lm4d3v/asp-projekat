#include "App.h"

#include <iostream>
#include <limits>

#include "game/Game.h"
#include "compression/FileCompressor.h"
#include "game/visualization/Visualization.h"
#include "main-menu/MainMenu.h"
#include "play-menu/PlayMenu.h"
#include "util/Util.h"
using std::cout, std::endl, std::cin;

bool App::running = false;
Game *App::game = nullptr;

bool App::is_running() {
    return App::running;
}

void App::start() {
    App::running = true;
}

void App::stop() {
    delete game;
    game = nullptr;
    App::running = false;
}

void App::run() {
    while (App::is_running()) {
        MainMenu::print();
        const auto option = static_cast<MainMenuOption>(
            Util::take_numeric_input<int>("Izbor: ", 0, 3)
        );

        switch (option) {
            case MainMenuOption::Exit: {
                App::stop();
                break;
            }
            case MainMenuOption::Play: {
                App::play();
                break;
            }
            case MainMenuOption::Load: {
                App::load();
                break;
            }
            case MainMenuOption::Analyze: {
                App::analyze();
                break;
            }
            case MainMenuOption::None: {
                Util::clear_console();
                break;
            }
        }
        Util::clear_console();
    }
    App::credits();
}

void App::credits() {
    cout
            << "\n"
            << "Hvala sto ste koristili ASPATRON, trade mark pending!"
            << "\n"
            << endl;
}

void App::play() {
    PlayMenu::print();

    const GameParams params = PlayMenu::get_input();
    if (!App::is_running()) {
        return;
    }

    delete game;
    game = new Game(params.player_generator_seed, params.game_generator_seed);
    game->set_params(params);
    game->simulate();

    cout << endl;

    const int visualize_choice = Util::take_numeric_input<int>(
        "Prikazati vizuelizaciju igre? (1 = da, 0 = ne): ", 0, 1
    );
    Util::empty_console();
    Util::clear_console();

    if (visualize_choice == 1) {
        Visualization visualization;
        visualization.run(params, game);
    }

    game->print_summary();

    cout
            << "Simulacija je gotova!" << "\n"
            << "\n"
            << "================================================" << "\n"
            << endl;

    const int save_choice = Util::take_numeric_input<int>(
        "Da li zelite da sacuvate partiju? (1 = da, 0 = ne): ", 0, 1
    );
    if (save_choice == 1) {
        App::save();
    } else {
        Util::empty_console();
    }
}

void App::save() {
    cout << endl;

    if (game == nullptr) {
        Util::print_red("Nema aktivne igre za cuvanje!");
        Util::pause_console();
        return;
    }

    Util::empty_console();

    char filename[256];
    cout << "Ime fajla: ";
    cin.getline(filename, 256);

    if (cin.fail() || filename[0] == '\0') {
        cin.clear();
        Util::empty_console();
        Util::print_red("Neispravno ime fajla!");
        Util::pause_console();
        return;
    }

    const auto block_size = Util::take_numeric_input<uint64_t>(
        "Velicina bloka: ", 1, std::numeric_limits<uint64_t>::max()
    );
    Util::empty_console();

    const bool saved = compression::FileCompressor::save(
        filename,
        game->get_params(),
        game->get_state()->get_actions(),
        block_size
    );

    cout << endl;

    if (saved)
        Util::print_green("Igra je uspesno sacuvana!");
    else
        Util::print_red("Doslo je do greske prilikom cuvanja igre!");

    cout << endl;

    Util::pause_console();
}

void App::load() {
    Util::empty_console();

    char filename[256];
    cout << "Ime fajla: ";
    cin.getline(filename, 256);

    if (cin.fail() || filename[0] == '\0') {
        cin.clear();
        Util::empty_console();
        Util::print_red("Neispravno ime fajla!");
        Util::pause_console();
        return;
    }

    GameParams params{};
    uint64_t block_size;
    char *actions = nullptr;

    const bool loaded = compression::FileCompressor::load(
        filename,
        params,
        block_size,
        actions
    );

    if (!loaded) {
        Util::print_red("Doslo je do greske prilikom ucitavanja igre!");

        delete[] actions;

        Util::pause_console();
        return;
    }

    // TODO: Create a Game using params and actions.

    Util::print_green("Igra je uspesno ucitana!");

    App::print_loaded_summary(params, block_size);

    delete[] actions;

    Util::pause_console();
}

void App::analyze() {
}

void App::print_loaded_summary(const GameParams &params, const uint64_t block_size) {
    cout << "\n============ INFORMACIJE O FAJLU ============\n\n";

    cout << "Informacije o partiji:\n"
            << "	Dimenzija table je " << params.size << "x" << params.size << ".\n"
            << "	Ocekivan broj frejmova je " << params.frame_count << ".\n"
            << "	Velicina bloka je " << block_size << ".\n\n";

    cout << "Parametri igre:\n"
            << "	Ver. ponavljanja akcije (p): "
            << params.probabilities.repeat_action_probability << ".\n"
            << "	Ver. deaktivacije (a): "
            << params.probabilities.deactivation_probability << ".\n"
            << "	Ver. aktivacije (b): "
            << params.probabilities.activation_probability << ".";

    cout << "\n\n==============================================\n\n";
}
