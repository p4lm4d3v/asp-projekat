#pragma once

#include "../types.h"

namespace compression {
    class Encoder {
    public:
        // Encodes one block. Frequencies are returned for the block header.
        // On success, out_data is allocated with new[] and must be delete[]'d
        // by the caller. Empty input succeeds with nullptr and size 0.
        static bool encode_block(
            const Byte *input,
            Size input_size,
            Frequency frequencies[SYMBOL_COUNT],
            Byte *&out_data,
            Size &out_size
        );
    };
}
