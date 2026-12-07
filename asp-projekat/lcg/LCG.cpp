#include "LCG.h"

#include <cmath>
using std::floor;

uint64_t LCG::next_int() {
    x = (LCG::A * x + LCG::C) % LCG::M;
    return x;
}

double LCG::next_double()
{
    auto u = (double)this->next_int();
    return u / (double)LCG::M;
}

uint64_t LCG::next_range(uint64_t min, uint64_t max)
{
    double u = this->next_double();
    return min + floor(u * (max - min + 1));
}


