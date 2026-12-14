#include "LCG.h"

#include <cmath>
using std::floor;

uint64_t LCG::next_int() {
    x = (LCG::A * x + LCG::C) % LCG::M;
    return x;
}

double LCG::next_double()
{
    const auto u = static_cast<double>(this->next_int());
    return u / static_cast<double>(LCG::M);
}

uint64_t LCG::next_range(const uint64_t min, const uint64_t max)
{
    const double u = this->next_double();
    const auto dmin = static_cast<double>(min);
    const auto dmax = static_cast<double>(max);
    const double range = dmax - dmin + 1;
    return static_cast<uint64_t>(dmin + floor(u * range));
}


