#include "Util.h"

#include <iostream>
using std::cout, std::endl;

void Util::print_green(const char* text) {
    if (!text) return;
    cout << "\033[32m" << text << "\033[0m" << endl;
}
