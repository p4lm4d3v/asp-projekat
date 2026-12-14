#include "PlayMenu.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

#include "application/App.h"
#include "lcg/LCG.h"
#include "util/Util.h"

using std::cout, std::endl;

void PlayMenu::print() {
    cout << "==================================================" << endl << endl;

    cout << "Izaberite jednu od opcija:" << endl
            << "	1. Unos kroz konzolu" << endl
            << "	2. Unos iz fajla" << endl
            << endl
            << "	0. Izlaz" << endl;
}

GameParams PlayMenu::get_input() {
    const auto option = static_cast<PlayMenuOption>(
        Util::take_numeric_input<int>("Izbor: ", 0, 2)
    );

    if (option == PlayMenuOption::Exit) {
        App::stop();
        return GameParams{};
    }

    const bool console = option == PlayMenuOption::ConsoleInput;

    cout << endl;
    Util::empty_console();
    if (!console) {
        std::ifstream file = Util::read_filename_and_open();
        if (!file.is_open()) {
            throw std::runtime_error("Neuspesno otvaranje datoteke sa parametrima!");
        }

        GameParams params{};
        params.probabilities = GameProbabilities{};

        if (!(file >> params.size
              >> params.frame_count
              >> params.game_generator_seed
              >> params.player_generator_seed
              >> params.probabilities.repeat_action_probability
              >> params.probabilities.deactivation_probability
              >> params.probabilities.activation_probability
              >> params.starting_frame
              >> params.ending_frame)) {
            throw std::runtime_error("Neispravan format datoteke sa parametrima!");
        }

        if (params.size < 2 || params.frame_count < 1 ||
            params.starting_frame < 1 || params.ending_frame < params.starting_frame ||
            params.ending_frame > params.frame_count) {
            throw std::runtime_error("Parametri u datoteci su van dozvoljenog opsega!");
        }

        return params;
    }
    GameParams params{};
    params.probabilities = GameProbabilities{};

    params.size = Util::take_numeric_input<uint64_t>(
        "Velicina mape (M): ", 2, 100
    );
    params.frame_count = Util::take_numeric_input<uint64_t>(
        "Broj frejmova (N): ", 1, 1000000
    );

    cout << endl;

    params.game_generator_seed = Util::take_numeric_input<uint64_t>(
        "Seed generatora igre: ", LCG::MIN_SEED, LCG::MAX_SEED
    );
    params.player_generator_seed = Util::take_numeric_input<uint64_t>(
        "Seed generatora igraca: ", LCG::MIN_SEED, LCG::MAX_SEED
    );

    cout << endl;

    params.probabilities.repeat_action_probability = Util::take_numeric_input<double>(
        "Verovatnoca ponavljanja akcije (p): ", 0.0, 1.0
    );
    params.probabilities.deactivation_probability = Util::take_numeric_input<double>(
        "Verovatnoca deaktivacije (a): ", 0.0, 1.0
    );
    params.probabilities.activation_probability = Util::take_numeric_input<double>(
        "Verovatnoca aktivacije (b): ", 0.0, 1.0
    );

    cout << endl;

    params.starting_frame = Util::take_numeric_input<uint64_t>(
        "Pocetni frejm (f1): ", 1, params.frame_count
    );
    params.ending_frame = Util::take_numeric_input<uint64_t>(
        "Krajnji frejm (f2): ", params.starting_frame, params.frame_count
    );

    return params;
}
