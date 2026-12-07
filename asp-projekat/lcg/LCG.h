#pragma once

#include <cstdint>
using std::uint64_t;

class LCG
{
private:
    static const uint64_t A = 1103515245;
    static const uint64_t C = 12345;

    uint64_t x;
public:
    static const uint64_t M = 2147483648;
    LCG(uint64_t seed) : x(seed) {};

    uint64_t next_int();
    double next_double();
    uint64_t next_range(uint64_t min, uint64_t max);
};

