#pragma once

#include "../types.h"

namespace compression {

class Decoder {
public:
    // Decodes exactly output_size symbols using the supplied frequency table.
    // The compressed input is non-owning. Caller owns the output buffer.
    static bool decode_block(const Frequency frequencies[SYMBOL_COUNT],
                             const Byte* compressed_data,
                             Size compressed_size,
                             Byte* output,
                             Size output_size);
};

}
