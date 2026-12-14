#pragma once

#include "../types.h"

namespace compression {

class BitReader {
    const Byte* data_;
    Size size_;
    Size byte_index_;
    Byte current_byte_;
    int bits_left_;

public:
    BitReader(const Byte* data, Size size);

    // Returns false when the input has no more bits.
    bool read_bit(Bit& out_bit);

    // Reads num_bits (0..64), MSB first.
    // Returns false for an invalid count or insufficient input.
    bool read_bits(int num_bits, Frequency& out_value);

    Size bytes_consumed() const;
    Size bits_remaining() const;
};

}
