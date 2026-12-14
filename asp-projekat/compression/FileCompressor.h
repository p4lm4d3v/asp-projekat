#pragma once

#include "application/game/Game.h"

class FileCompressor {
public:
    FileCompressor() = delete;

    static bool save(
        const char* filename,
        const GameParams& params,
        const char* actions
    );

    static bool load(
        const char* filename,
        GameParams& params,
        char*& actions
    );
};