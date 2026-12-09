#pragma once



class App {
    static bool running;

public:
    App() = delete;

    static bool is_running();
    static void start();
    static void stop();
    static void run();
};