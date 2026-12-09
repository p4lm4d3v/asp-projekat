#include "PlayMenu.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <pstl/execution_defs.h>

#include "application/App.h"
#include "lcg/LCG.h"
#include "util/Util.h"

using std::cout, std::endl;

void PlayMenu::print() {
    cout << "================= NOVA PARTIJA =================" << endl << endl;

    cout << "Izaberite jednu od opcija:" << endl
            << "\t1. Unos kroz konzolu" << endl
            << "\t2. Unos iz fajla" << endl
            << endl
            << "\t0. Izlaz" << endl;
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

    GameParams params{};

    cout << endl;
    Util::empty_console();
    if (!console) {
        std::ifstream input_file = Util::read_filename_and_open();

        input_file >> params.size;
        input_file >> params.frame_count;
        input_file >> params.game_generator_seed;
        input_file >> params.player_generator_seed;
        input_file >> params.probabilities.repeat_action_probability;
        input_file >> params.probabilities.deactivation_probability;
        input_file >> params.probabilities.activation_probability;
        input_file >> params.starting_frame;
        input_file >> params.ending_frame;
    } else {
        params.size = Util::take_numeric_input<int>(
            "Velicina mape (M): ", 2, 10
        );
        params.frame_count = Util::take_numeric_input<int>(
            "Broj frejmova (N): ", 1, 1000
        );

        cout << endl;

        params.game_generator_seed = Util::take_numeric_input<uint64_t>(
            "Seed generatora igre: ", LCG::MIN_SEED, LCG::MAX_SEED
        );
        params.player_generator_seed = Util::take_numeric_input<uint64_t>(
            "Seed generator igraca: ", LCG::MIN_SEED, LCG::MAX_SEED
        );

        cout << endl;

        params.probabilities.repeat_action_probability = Util::take_numeric_input<double>(
            "Verovatnoca ponavljanja akcije (p): ", 0.0, 1.0
        );
        params.probabilities.deactivation_probability = Util::take_numeric_input<double>(
            "Verovatnoca deaktivacije (a): ", 0.0, 1.0
        );
        params.probabilities.activation_probability = Util::take_numeric_input<double>(
            "Verovatnoca akcije (b): ", 0.0, 1.0
        );

        cout << endl;

        params.starting_frame = Util::take_numeric_input<uint64_t>(
            "Pocetni frejm (f1): ", 1, params.frame_count
        );
        params.ending_frame = Util::take_numeric_input<uint64_t>(
            "EndingFrame (f2): ", 1, params.frame_count
        );
    }
    return params;
}
