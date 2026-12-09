#pragma once
#include <iosfwd>


class Util {
    enum Color { GREEN = 0, RED = 1 };

    static void _print_color(const char *text, Color color);

public:
    static void print_green(const char *text);

    static void print_red(const char *text);

    static void clear_console();

    static void pause_console(const char *text);

    static void empty_console();

    template<typename T>
    static T take_numeric_input(const char *text, T bottom, T top);

    static std::ifstream read_filename_and_open();
};
