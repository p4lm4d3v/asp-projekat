#include "Game.h"

#include <iostream>
#include <limits>
using std::cout, std::endl, std::cin;


InputChoice parse_input_choice(const int choice) {
    switch (choice) {
        case 0: return InputChoice::Exit;
        case 1: return InputChoice::Play;
        case 2: return InputChoice::Save;
        case 3: return InputChoice::Load;
        case 4: return InputChoice::ContinueRewind;
        case 5: return InputChoice::Analyze;
        default: return InputChoice::None;
    }
}

void Game::print_menu() {
    cout << "================================================" << endl
            << "                  ASP - IGRICA                  " << endl
            << "================================================" << endl << endl;

    cout << "Izaberite jednu od opcija: " << endl
            << "\t" << "1. Igraj" << endl
            << "\t" << "2. Sacuvaj" << endl
            << "\t" << "3. Ucitaj" << endl
            << "\t" << "4. Premotaj / Nastavi" << endl
            << "\t" << "5. Analiza" << endl << endl
            << "\t" << "0. Izlaz" << endl
            << "Izbor: ";
}

InputChoice Game::get_menu_input() {
    int ichoice;
    if (!(std::cin >> ichoice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return InputChoice::None;
    }
    return parse_input_choice(ichoice);
}

void Game::clear_console() {
    std::system("cls");
}

void Game::pause_console() {
    cout << "Kliknite bilo koje dugme da nastavite...";

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    std::cin.get();
}

bool Game::is_running() const {
    return this->running;
}

void Game::run() {
    this->running = true;
}

void Game::stop() {
    this->running = false;
}
