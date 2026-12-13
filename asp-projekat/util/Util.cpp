// ReSharper disable CppTooWideScopeInitStatement
#include "Util.h"

#include <assert.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <cmath>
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

void Util::pause_console() {
    cout << "Kliknite bilo koje dugme da nastavite...";
    std::cin.get();
}

void Util::pause_console(const char *text) {
    cout << text;
    std::cin.get();
}

void Util::empty_console() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::ifstream Util::read_filename_and_open() {
    char filename[256];
    std::cout << "Ime fajla: ";
    std::cin.getline(filename, 256);

    std::cout << "Filename: [" << filename << "]\n";

    std::ifstream file;
    file.open(filename);

    std::cout << "is_open: " << std::boolalpha
            << file.is_open() << '\n';

    return file;
}

double Util::round_with_precision(const double value, const uint64_t precision) {
    const double factor = std::pow(10.0, precision);
    return std::round(value * factor) / factor;
}

double Util::percentage_of(const double value, const double of, const uint64_t precision) {
    assert(of != 0.0);
    return Util::round_with_precision(value / of * 100, precision);
}

double Util::percentage_of(const uint64_t value, const uint64_t of, const uint64_t precision) {
    return Util::percentage_of(
        static_cast<double>(value),
        static_cast<double>(of),
        precision
    );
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
