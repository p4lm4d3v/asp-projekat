#include "Encoder.h"

#include "../bit-rw/BitWriter.h"
#include "../tree/HTree.h"

#include <limits>

namespace compression {

bool Encoder::encode_block(const Byte* input, const Size input_size,
                           Frequency frequencies[SYMBOL_COUNT],
                           Byte*& out_data,
                           Size& out_size) {
    out_data = nullptr;
    out_size = 0;

    if (frequencies == nullptr || (input_size > 0 && input == nullptr))
        return false;

    for (Size i = 0; i < SYMBOL_COUNT; ++i)
        frequencies[i] = 0;

    if (input_size == 0) return true;

    for (Size i = 0; i < input_size; ++i) {
        const Symbol symbol = input[i];
        if (frequencies[symbol] == std::numeric_limits<Frequency>::max())
            return false;
        ++frequencies[symbol];
    }

    HTree tree;
    if (!tree.build(frequencies)) return false;

    BitWriter writer;
    for (Size i = 0; i < input_size; ++i) {
        const Bit* code_bits = nullptr;
        BitCount code_length = 0;
        if (!tree.get_code(input[i], code_bits, code_length)) return false;

        for (BitCount bit = 0; bit < code_length; ++bit) {
            if (!writer.write_bit(code_bits[bit])) return false;
        }
    }

    if (!writer.flush()) return false;
    out_data = writer.release(out_size);
    return true;
}

}
