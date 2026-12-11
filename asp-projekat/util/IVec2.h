#pragma once


struct IVec2 {
    uint64_t x;
    uint64_t y;

    IVec2(const uint64_t x, const uint64_t y) : x(x), y(y) {}
};
