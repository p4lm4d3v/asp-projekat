#pragma once

#include <cstdint>

#include "util/Util.h"

class ProgressBar {
    static constexpr uint64_t LENGTH = 32;
    static constexpr char EMPTY_CHAR = '.';
    static constexpr char FULL_CHAR = '#';

    char progress[LENGTH + 1];
    double progress_ratio;

public:
    ProgressBar()
        : progress_ratio(0.0)
    {
        reset();
    }

    void reset();
    void step(uint64_t iteration, uint64_t frame_count);
    void print() const;

    const char* c_str() const { return progress; }
    double ratio() const { return progress_ratio; }
};
