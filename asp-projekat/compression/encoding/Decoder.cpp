#include "Decoding.h"

#include "../bit-rw/BitReader.h"
#include "../tree/HTree.h"

#include <limits>

namespace compression {

bool Decoder::decode_block(const Frequency frequencies[SYMBOL_COUNT],
                           const Byte* compressed_data,
                           const Size compressed_size,
                           Byte* output,
                           const Size output_size) {
    if (frequencies == nullptr ||
        (compressed_size > 0 && compressed_data == nullptr) ||
        (output_size > 0 && output == nullptr)) {
        return false;
    }

    if (output_size == 0) {
        if (compressed_size != 0) return false;
        for (Size i = 0; i < SYMBOL_COUNT; ++i)
            if (frequencies[i] != 0) return false;
        return true;
    }

    Frequency frequency_sum = 0;
    Size distinct_symbols = 0;

    for (Size i = 0; i < SYMBOL_COUNT; ++i) {
        if (frequencies[i] > std::numeric_limits<Frequency>::max() - frequency_sum)
            return false;

        frequency_sum += frequencies[i];
        if (frequencies[i] != 0) ++distinct_symbols;
    }

    if (frequency_sum != output_size || distinct_symbols == 0)
        return false;

    HTree tree;
    if (!tree.build(frequencies)) return false;

    BitReader reader(compressed_data, compressed_size);
    const HNode* root = tree.root();
    if (root == nullptr) return false;

    if (root->is_leaf()) {
        for (Size i = 0; i < output_size; ++i) {
            Bit ignored_bit = false;
            if (!reader.read_bit(ignored_bit)) return false;
            output[i] = root->symbol;
        }
        return true;
    }

    for (Size i = 0; i < output_size; ++i) {
        const HNode* node = root;

        while (!node->is_leaf()) {
            Bit bit = false;
            if (!reader.read_bit(bit)) return false;

            node = bit ? node->right : node->left;
            if (node == nullptr) return false;
        }

        output[i] = node->symbol;
    }

    return true;
}

}
