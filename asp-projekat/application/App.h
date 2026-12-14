#pragma once
#include <cstdint>

struct GameParams;
class Game;

class App {
    static bool running;
    static Game *game;

    // Display the credits at the end of the program
    static void credits();

    // Runs the play menu. Handles all the operations needed
    // to create and run a new game
    static void play();

    // Saves the current loaded game into a binary file
    // with a name given by the user, using Huffman compression
    static void save();

    // Loads the file given by the user and runs the check of equality
    // by the given politic of saving keyframes
    static void load();

    // Either shows by going to the given frame, or generates
    // new keyframes after the give frame, determined by the user
    static void continue_rewind();

    // Using the ternary and linear search on the keyframes of the game
    // analyzes and compares them to check which one is faster, and better
    static void analyze();

    // Print the summary of the loaded data after the use of App::load()
    static void print_loaded_summary(const GameParams& params, uint64_t block_size);

public:
    App() = delete;

    static bool is_running();

    // Flips running to true to 'start' the application
    static void start();

    // Flips the running to false to 'stop' the application
    static void stop();

    // Main entry point to the application.
    // Handles all the input and processing of it
    static void run();
};