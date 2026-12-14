#include "MainMenu.h"

#include <iostream>
using std::cout, std::endl;

void MainMenu::print() {
    cout
            << "================================================" << endl
            << "                    ASPATRON                    " << endl
            << "================================================" << endl << endl;

    cout << "Izaberite jednu od opcija: " << endl
            << "	" << "1. Igraj" << endl
            << "	" << "2. Ucitaj" << endl
            << "	" << "3. Analiza" << endl
            << endl
            << "	" << "0. Izlaz" << endl;
}
