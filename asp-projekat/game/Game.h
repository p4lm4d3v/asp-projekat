#pragma once

enum class InputChoice {
    None = -1,
    Exit = 0,
    Play = 1,
    Save = 2,
    Load = 3,
    ContinueRewind = 4,
    Analyze = 5,
};

InputChoice parse_input_choice(int choice);

class Game {
    bool running;
public:
    Game() : running(false) {}

    static void print_menu();
    static InputChoice get_menu_input();
    static void clear_console();
    static void pause_console();

    bool is_running() const;
    void run();
    void stop();
};