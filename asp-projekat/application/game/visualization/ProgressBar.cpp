#include "ProgressBar.h"

#include <iostream>

#include "util/Util.h"

using std::cout, std::endl;

void ProgressBar::reset() {
    progress_ratio = 0.0;
    for (uint64_t i = 0; i < LENGTH; ++i)
        progress[i] = EMPTY_CHAR;
    progress[LENGTH] = '\0';
}

void ProgressBar::step(const uint64_t iteration, const uint64_t frame_count) {
    progress_ratio = static_cast<double>(iteration + 1) / static_cast<double>(frame_count);

    const auto filled = static_cast<uint64_t>(progress_ratio * LENGTH);

    for (uint64_t j = 0; j < LENGTH; ++j)
        progress[j] = j < filled ? FULL_CHAR : EMPTY_CHAR;

    progress[LENGTH] = '\0';
}

void ProgressBar::print() const {
    cout << "[" << progress << "] "
         << Util::percentage_of(progress_ratio * 100.0, 100.0, 0) << "%";
}
