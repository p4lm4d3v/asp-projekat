#include "MainMenu.h"

#include <iostream>
using std::cout, std::endl;

void MainMenu::print() {
    cout
            << "==================================================" << endl
            << "                    ASPATRON                    " << endl
            << "==================================================" << endl << endl;

    cout << "Izaberite jednu od opcija: " << endl
            << "\t" << "1. Igraj" << endl
            << "\t" << "2. Sacuvaj" << endl
            << "\t" << "3. Ucitaj" << endl
            << "\t" << "4. Premotaj / Nastavi" << endl
            << "\t" << "5. Analiza" << endl
            << endl
            << "\t" << "0. Izlaz" << endl;
}
