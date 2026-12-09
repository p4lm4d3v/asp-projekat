#pragma once
#include <cstdint>
#include <iostream>
using std::cout, std::endl;

enum class PlayMenuOption {
    Exit = 0,
    ConsoleInput = 1,
    FileInput = 2,
};

struct GameParameters {
    int size;
    int frame_count;
    uint64_t game_generator_seed;
    uint64_t player_generator_seed;
    double repeat_action_probability;
    double deactivation_probability;
    double action_probability;
    uint64_t starting_frame;
    uint64_t ending_frame;

    void print() const {
        cout
                << size << endl
                << frame_count << endl
                << game_generator_seed << endl
                << player_generator_seed << endl
                << repeat_action_probability << endl
                << deactivation_probability << endl
                << action_probability << endl
                << starting_frame << endl
                << ending_frame << endl
                << endl;
    }
};

class PlayMenu {
public:
    static void print();

    static GameParameters get_input();
};
