// ReSharper disable CppTooWideScopeInitStatement
#include "App.h"

#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>

#include "game/Game.h"
#include "compression/FileCompressor.h"
#include "game/visualization/Visualization.h"
#include "lcg/LCG.h"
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
    game = nullptr;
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
            Util::take_numeric_input<int>("Izbor: ", 0, 5)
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
            case MainMenuOption::Save: {
                App::save();
                break;
            }
            case MainMenuOption::Load: {
                App::load();
                break;
            }
            case MainMenuOption::ContinueRewind: {
                App::continue_rewind();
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
            << "Hvala sto ste koristili ASPATRON!" << "\n"
            << "Napravio: Mateja Djokic 2025/0397" << "\n"
            << "Decembar 2026." << "\n"
            << "\n"
            << endl;
}

void App::play() {
    PlayMenu::print();

    GameParams params{};
    try {
        params = PlayMenu::get_input();
    } catch (const std::exception &e) {
        Util::print_red(e.what());
        Util::pause_console();
        return;
    }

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

    const int save_choice = Util::take_numeric_input<int>(
        "Da li zelite da sacuvate partiju? (1 = da, 0 = ne): ", 0, 1
    );
    if (save_choice == 1) {
        App::save();
    } else {
        Util::empty_console();
        Util::pause_console("Simulacija je gotova!\nKliknite bilo koje dugme da nastavite...");
    }
}

void App::save() {
    if (game == nullptr) {
        Util::print_red("Nema aktivne igre za cuvanje!");
        Util::empty_console();
        Util::pause_console();
        return;
    }

    Util::empty_console();

    char filename[256];
    cout << "Ime izlazne binarne datoteke: ";
    cin.getline(filename, 256);

    if (cin.fail()) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        Util::print_red("Predugacko ili neispravno ime fajla!");
        Util::pause_console();
        return;
    }

    if (filename[0] == '\0') {
        Util::print_red("Neispravno ime fajla!");
        Util::pause_console();
        return;
    }

    const int input_mode = Util::take_numeric_input<int>(
        "Unos velicine bloka (1 = konzola, 2 = fajl): ", 1, 2
    );
    Util::empty_console();

    uint64_t block_size = 0;
    if (input_mode == 1) {
        block_size = Util::take_numeric_input<uint64_t>(
            "Velicina bloka (B): ", 1, std::numeric_limits<uint64_t>::max()
        );
        Util::empty_console();
    } else {
        std::ifstream cfg = Util::read_filename_and_open();
        if (!cfg.is_open() || !(cfg >> block_size) || block_size == 0) {
            Util::print_red("Neispravna datoteka ili velicina bloka!");
            Util::pause_console();
            return;
        }
    }

    const bool saved = compression::FileCompressor::save(
        filename,
        game->get_params(),
        game->get_state()->get_actions(),
        block_size
    );

    if (saved) {
        Util::print_green("Igra je uspesno sacuvana!");
        compression::FileCompressor::print_compression_report(
            game->get_state()->get_actions(),
            game->get_params().frame_count,
            block_size
        );
    } else {
        Util::print_red("Doslo je do greske prilikom cuvanja igre!");
    }

    Util::pause_console();
}

void App::load() {
    Util::empty_console();

    char filename[256];
    cout << "Ime binarne datoteke: ";
    cin.getline(filename, 256);

    if (cin.fail()) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        Util::print_red("Predugacko ili neispravno ime fajla!");
        Util::pause_console();
        return;
    }

    if (filename[0] == '\0') {
        Util::print_red("Neispravno ime fajla!");
        Util::pause_console();
        return;
    }

    const int input_mode = Util::take_numeric_input<int>(
        "Unos politike kljucnih snimaka (1 = konzola, 2 = fajl): ", 1, 2
    );
    Util::empty_console();

    int policy = 0;
    uint64_t period_T = 1;

    if (input_mode == 1) {
        policy = Util::take_numeric_input<int>(
            "Politika formiranja kljucnih snimaka (0 = periodicno na T frejmova, 1 = pri promeni akcije): ",
            0,
            1
        );
        Util::empty_console();
        if (policy == 0) {
            period_T = Util::take_numeric_input<uint64_t>(
                "Perioda cuvanja snimaka (T): ",
                1,
                std::numeric_limits<uint64_t>::max()
            );
            Util::empty_console();
        }
    } else {
        std::ifstream cfg = Util::read_filename_and_open();
        if (!cfg.is_open() || !(cfg >> policy) || (policy != 0 && policy != 1)) {
            Util::print_red("Neispravna datoteka ili politika snimaka!");
            Util::pause_console();
            return;
        }
        if (policy == 0) {
            if (!(cfg >> period_T) || period_T == 0) {
                Util::print_red("Neispravna perioda T u datoteci!");
                Util::pause_console();
                return;
            }
        }
    }

    GameParams params{};
    uint64_t block_size = 0;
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

    const bool had_previous_game = game != nullptr;
    bool sequences_match = false;
    if (had_previous_game) {
        const GameParams &prev_params = game->get_params();
        const char *prev_actions = game->get_state()->get_actions();
        if (prev_params.frame_count == params.frame_count && prev_actions != nullptr) {
            sequences_match = true;
            for (uint64_t i = 0; i < params.frame_count; ++i) {
                if (prev_actions[i] != actions[i]) {
                    sequences_match = false;
                    break;
                }
            }
        }
    }

    delete game;
    game = new Game(params.player_generator_seed, params.game_generator_seed);
    game->set_params(params);
    game->replay_and_index(actions, policy, period_T);

    delete[] actions;

    Util::print_green("Igra je uspesno ucitana i indeksirana!");

    App::print_loaded_summary(params, block_size);

    if (had_previous_game) {
        if (sequences_match) {
            Util::print_green("Provera podudarnosti nizova akcija: NIZOVI SU IDENTICNI!");
        } else {
            Util::print_red("Provera podudarnosti nizova akcija: NIZOVI SE RAZLIKUJU!");
        }
    } else {
        cout << "Provera podudarnosti nizova akcija: Nema prethodno odigrane partije u ovoj sesiji.\n";
    }

    cout << "Ukupan broj formiranih kljucnih snimaka: " << game->get_keyframe_count() << ".\n\n";

    Util::pause_console();
}

void App::continue_rewind() {
    if (game == nullptr || !game->has_keyframes()) {
        Util::print_red("Morate prvo ucitati partiju sa kljucnim snimcima (stavka 3)!");
        Util::empty_console();
        Util::pause_console();
        return;
    }

    Util::empty_console();
    cout << "==================================================" << endl << endl
            << "	1. Premotavanje na frejm f" << endl
            << "	2. Nastavak igre od frejma f" << endl
            << endl
            << "	0. Nazad" << endl;

    const int sub_option = Util::take_numeric_input<int>("Izbor: ", 0, 2);
    Util::empty_console();
    if (sub_option == 0) return;

    const int input_mode = Util::take_numeric_input<int>(
        "Unos parametara (1 = konzola, 2 = fajl): ", 1, 2
    );
    Util::empty_console();

    const uint64_t max_frame = game->get_params().frame_count;

    if (sub_option == 1) {
        uint64_t target_frame = 0;
        if (input_mode == 1) {
            target_frame = Util::take_numeric_input<uint64_t>(
                "Ciljni frejm f: ", 0, max_frame
            );
            Util::empty_console();
        } else {
            std::ifstream cfg = Util::read_filename_and_open();
            if (!cfg.is_open() || !(cfg >> target_frame) || target_frame > max_frame) {
                Util::print_red("Neispravna datoteka ili ciljni frejm van opsega [0, N]!");
                Util::pause_console();
                return;
            }
        }

        game->rewind_and_verify(target_frame);
        Util::pause_console();
    } else {
        uint64_t target_frame = 0;
        uint64_t new_player_seed = 0;
        uint64_t extra_frames = 0;

        if (input_mode == 1) {
            target_frame = Util::take_numeric_input<uint64_t>(
                "Frejm od kojeg se nastavlja (f): ", 0, max_frame
            );
            new_player_seed = Util::take_numeric_input<uint64_t>(
                "Novi seed generatora igraca: ", LCG::MIN_SEED, LCG::MAX_SEED
            );
            extra_frames = Util::take_numeric_input<uint64_t>(
                "Broj novih frejmova (K): ", 1, 1000000
            );
            Util::empty_console();
        } else {
            std::ifstream cfg = Util::read_filename_and_open();
            if (!cfg.is_open() || !(cfg >> target_frame >> new_player_seed >> extra_frames) ||
                target_frame > max_frame || new_player_seed > LCG::MAX_SEED || extra_frames == 0) {
                Util::print_red("Neispravni parametri za nastavak igre u datoteci!");
                Util::pause_console();
                return;
            }
        }

        game->continue_from_frame(target_frame, new_player_seed, extra_frames);
        Util::print_green("Igra je uspesno nastavljena i novi kljucni snimci su dodati!");
        cout << "Novi ukupan broj frejmova (N): " << game->get_params().frame_count << "\n"
                << "Novi ukupan broj kljucnih snimaka: " << game->get_keyframe_count() << "\n\n";
        Util::pause_console();
    }
}

void App::analyze() {
    if (game == nullptr || !game->has_keyframes()) {
        Util::print_red("Morate prvo ucitati partiju sa kljucnim snimcima (stavka 3)!");
        Util::empty_console();
        Util::pause_console();
        return;
    }

    Util::empty_console();
    const int input_mode = Util::take_numeric_input<int>(
        "Unos parametara analize (1 = konzola, 2 = fajl): ", 1, 2
    );
    Util::empty_console();

    uint64_t query_count = 0;
    uint64_t query_seed = 0;

    if (input_mode == 1) {
        query_count = Util::take_numeric_input<uint64_t>(
            "Broj upita (Q): ", 1, 10000000
        );
        query_seed = Util::take_numeric_input<uint64_t>(
            "Pocetna vrednost (seed) generatora zahteva: ", LCG::MIN_SEED, LCG::MAX_SEED
        );
        Util::empty_console();
    } else {
        std::ifstream cfg = Util::read_filename_and_open();
        if (!cfg.is_open() || !(cfg >> query_count >> query_seed) ||
            query_count == 0 || query_seed > LCG::MAX_SEED) {
            Util::print_red("Neispravna datoteka ili parametri analize!");
            Util::pause_console();
            return;
        }
    }

    const uint64_t max_frame = game->get_params().frame_count;
    const char *actions_buf = game->get_state()->get_actions();

    auto run_search_stats = [&](const Game &target_game, double &avg_tern, uint64_t &max_tern, double &avg_seq,
                                uint64_t &max_seq) {
        LCG query_rng(query_seed);
        uint64_t total_tern = 0;
        max_tern = 0;
        uint64_t total_seq = 0;
        max_seq = 0;

        for (uint64_t q = 0; q < query_count; ++q) {
            const uint64_t target_frame = query_rng.next_range(0, max_frame);

            uint64_t tern_cmp = 0;
            const uint64_t t_idx = target_game.ternary_search_keyframe(target_frame, tern_cmp);

            uint64_t seq_cmp = 0;
            const uint64_t s_idx = target_game.sequential_search_keyframe(target_frame, seq_cmp);

            if (t_idx != s_idx) {
                Util::print_red("Upozorenje: Neslaganje rezultata pretrage!");
            }

            total_tern += tern_cmp;
            if (tern_cmp > max_tern) max_tern = tern_cmp;

            total_seq += seq_cmp;
            if (seq_cmp > max_seq) max_seq = seq_cmp;
        }

        avg_tern = static_cast<double>(total_tern) / static_cast<double>(query_count);
        avg_seq = static_cast<double>(total_seq) / static_cast<double>(query_count);
    };

    double avg_tern_cur = 0.0, avg_seq_cur = 0.0;
    uint64_t max_tern_cur = 0, max_seq_cur = 0;
    run_search_stats(*game, avg_tern_cur, max_tern_cur, avg_seq_cur, max_seq_cur);

    cout << "\n==================================================\n\n";
    cout << "Broj kljucnih snimaka (trenutna politika): " << game->get_keyframe_count() << "\n"
            << "Broj upita (Q):                            " << query_count << "\n\n";

    cout << std::fixed << std::setprecision(2);
    cout << "1. Ternarna pretraga (trenutni skup snimaka):\n"
            << "	Prosecan broj poredjenja:   " << avg_tern_cur << "\n"
            << "	Maksimalan broj poredjenja: " << max_tern_cur << "\n\n";

    cout << "2. Sekvencijalna pretraga (trenutni skup snimaka):\n"
            << "	Prosecan broj poredjenja:   " << avg_seq_cur << "\n"
            << "	Maksimalan broj poredjenja: " << max_seq_cur << "\n\n";

    if (actions_buf != nullptr) {
        const uint64_t alt_period = game->get_keyframe_period() > 0 ? game->get_keyframe_period() : 1;

        Game policy0_game(game->get_params().player_generator_seed, game->get_params().game_generator_seed);
        policy0_game.set_params(game->get_params());
        policy0_game.replay_and_index(actions_buf, 0, alt_period);

        Game policy1_game(game->get_params().player_generator_seed, game->get_params().game_generator_seed);
        policy1_game.set_params(game->get_params());
        policy1_game.replay_and_index(actions_buf, 1, 1);

        double avg_t0 = 0.0, avg_s0 = 0.0, avg_t1 = 0.0, avg_s1 = 0.0;
        uint64_t max_t0 = 0, max_s0 = 0, max_t1 = 0, max_s1 = 0;

        run_search_stats(policy0_game, avg_t0, max_t0, avg_s0, max_s0);
        run_search_stats(policy1_game, avg_t1, max_t1, avg_s1, max_s1);

        cout << "Poredjenje politika formiranja snimaka (isti Q upita):\n"
                << "\tPolitika 0 (T=" << alt_period << ", snimaka: " << policy0_game.get_keyframe_count() << "):\n"
                << "\t\tTernarna:" << "\n"
                << "\t\t\tprosek = " << avg_t0 << "\n"
                << "\t\t\tmax = " << max_t0 << "\n"
                << "\t\tSekvencijalna:" << "\n"
                << "\t\t\tprosek = " << avg_s0 << "\n"
                << "\t\t\tmax = " << max_s0 << "\n"
                << "\tPolitika 1 (promena akcije, snimaka: " << policy1_game.get_keyframe_count() << "):\n"
                << "\t\tTernarna:" << "\n"
                << "\t\t\tprosek = " << avg_t1 << "\n"
                << "\t\t\tmax = " << max_t1 << "\n"
                << "\t\tSekvencijalna:" << "\n"
                << "\t\t\tprosek = " << avg_s1 << "\n"
                << "\t\t\tmax = " << max_s1 << "\n\n";
    }

    cout << "==================================================\n\n";

    Util::pause_console();
}

void App::print_loaded_summary(const GameParams &params, const uint64_t block_size) {
    cout << "\n==================================================\n\n";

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

    cout << "\n\n==================================================\n\n";
}
