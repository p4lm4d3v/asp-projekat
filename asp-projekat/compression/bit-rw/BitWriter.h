#pragma once

#include "../types.h"

namespace compression {

class BitWriter {
    Byte* buffer_;
    Size size_;
    Size capacity_;
    Byte current_byte_;
    int bits_in_byte_;
    bool failed_;

    bool append_byte(Byte byte);
    bool reserve(Size required);

public:
    BitWriter();
    ~BitWriter();

    BitWriter(const BitWriter&) = delete;
    BitWriter& operator=(const BitWriter&) = delete;

    bool write_bit(Bit bit);
    bool write_bits(Frequency value, int num_bits);
    bool flush();

    const Byte* data() const;
    Size size() const;

    // Transfers ownership of the byte buffer to the caller.
    // The caller must release it with delete[].
    Byte* release(Size& out_size);
};

}
