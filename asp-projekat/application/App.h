#pragma once
#include <cstdint>

struct GameParams;
class Game;

class App {
    static bool running;
    static Game *game;

    static void credits();

    static void play();

    static void save();

    static void load();

    static void continue_rewind();

    static void analyze();

    static void print_loaded_summary(const GameParams& params, uint64_t block_size);

public:
    App() = delete;

    static bool is_running();

    static void start();

    static void stop();

    static void run();
};
