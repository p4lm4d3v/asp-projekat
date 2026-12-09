// ReSharper disable CppTooWideScopeInitStatement
#include "Util.h"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
using std::cout, std::endl;

void Util::_print_color(const char *text, const Color color) {
    if (!text) return;
    switch (color) {
        case Color::GREEN: cout << "\033[32m";
            break;
        case Color::RED: cout << "\033[31m";
            break;
    }
    cout << text << "\033[0m" << endl;
}

void Util::print_green(const char *text) {
    Util::_print_color(text, Color::GREEN);
}

void Util::print_red(const char *text) {
    Util::_print_color(text, Color::RED);
}

void Util::clear_console() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void Util::pause_console(const char* text = "Kliknite bilo koje dugme da nastavite...") {
    cout << text;
    std::cin.get();
}

void Util::empty_console() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::ifstream Util::read_filename_and_open() {
    constexpr int BUFFER_SIZE = 256;
    char filename[BUFFER_SIZE];

    while (true) {
        cout << "Ime fajla: ";

        if (!std::cin.getline(filename, BUFFER_SIZE)) {
            if (std::cin.eof())
                throw std::runtime_error("Neocekivan kraj ulaza.");

            Util::empty_console();
            Util::print_red("Predugacko ime fajla, pokusajte ponovo.");
        }

        std::ifstream file;
        file.open(filename);

        if (file.is_open())
            return file;

        Util::print_red("Greska pri otvaranju fajla.");
    }
}

template<typename T>
T Util::take_numeric_input(const char *text, const T bottom, const T top) {
    T value{};

    while (true) {
        cout << text;

        if (std::cin >> value && value >= bottom && value <= top)
            return value;

        if (std::cin.eof())
            throw std::runtime_error("Neocekivan kraj ulaza.");

        Util::empty_console();
        print_red("Greska pri unosu, pokusajte ponovo!");
    }
}

template int Util::take_numeric_input<int>(const char *, int, int);

template uint64_t Util::take_numeric_input<uint64_t>(const char *, uint64_t, uint64_t);

template double Util::take_numeric_input<double>(const char *, double, double);
