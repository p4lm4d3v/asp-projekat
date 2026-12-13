#pragma once

class Game;

class App {
    static bool running;
    static Game* game;

    static void credits();
    static void play();
    static void save();
    static void load();
    static void continue_rewind();
    static void analyze();
public:
    App() = delete;

    static bool is_running();
    static void start();
    static void stop();
    static void run();
};
