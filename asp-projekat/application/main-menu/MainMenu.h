#pragma once


enum class MainMenuOption {
    None = -1,
    Exit = 0,
    Play = 1,
    Save = 2,
    Load = 3,
    ContinueRewind = 4,
    Analyze = 5,
};

class MainMenu {
public:
    // Prints the header of the app
    static void print();
};