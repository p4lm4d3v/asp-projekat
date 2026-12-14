#pragma once

#include <cstdint>

#include "../game/Game.h"

namespace compression {

class FileCompressor {
public:
    FileCompressor() = delete;

    static bool save(
        const char* filename,
        const GameParams& params,
        const char* actions,
        uint64_t block_size
    );

    static bool load(
        const char* filename,
        GameParams& params,
        uint64_t& block_size,
        char*& actions
    );
};

}
