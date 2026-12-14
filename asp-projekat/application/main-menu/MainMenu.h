#pragma once


enum class MainMenuOption {
    None = -1,
    Exit = 0,
    Play = 1,
    Load = 2,
    Analyze = 3,
};

class MainMenu {
public:
    static void print();
};
