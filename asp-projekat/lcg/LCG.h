#pragma once

#include <cstdint>
using std::uint64_t;

class LCG
{
    static constexpr uint64_t A = 1103515245;
    static constexpr uint64_t C = 12345;

    uint64_t x;
public:
    static constexpr uint64_t M = 2147483648; // 2^31
    static constexpr uint64_t MIN_SEED = 0;
    static constexpr uint64_t MAX_SEED = LCG::M - 1; // 2^31 - 1

    explicit LCG(const uint64_t seed) : x(seed) {};

    uint64_t get_state() const { return x; }
    void set_state(const uint64_t state) { x = state; }

    uint64_t next_int();
    double next_double();
    uint64_t next_range(uint64_t min, uint64_t max);
};
