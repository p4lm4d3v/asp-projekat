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

    cout << endl;
    Util::empty_console();
    if (!console) {
        try {
            std::ifstream file = Util::read_filename_and_open();

            GameParams params{};
            params.probabilities = GameProbabilities{};

            file >> params.size;
            file >> params.frame_count;
            file >> params.game_generator_seed;
            file >> params.player_generator_seed;
            file >> params.probabilities.activation_probability;
            file >> params.probabilities.deactivation_probability;
            file >> params.probabilities.repeat_action_probability;
            file >> params.starting_frame;
            file >> params.ending_frame;

            return params;
        } catch (const std::exception &e) {
            std::cerr << "EXCEPTION: " << e.what() << '\n';
            throw;
        }
    } else {
        GameParams params{};
        params.probabilities = GameProbabilities{};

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
            "Kranji frejm (f2): ", 1, params.frame_count
        );

        return params;
    }
}
