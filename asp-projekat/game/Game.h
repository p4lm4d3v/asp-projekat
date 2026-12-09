#pragma once



class Game {
    static bool running;

public:
    Game() = delete;

    static bool is_running();
    static void run();
    static void stop();
};