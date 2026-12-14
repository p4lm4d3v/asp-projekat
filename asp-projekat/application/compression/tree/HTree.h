#pragma once

#include "../types.h"
#include "HNode.h"

namespace compression {

class HTree {
    HNode* nodes_;
    Size node_count_;
    HNode* root_;
    Frequency frequencies_[SYMBOL_COUNT];
    Bit codes_[SYMBOL_COUNT][MAX_HUFFMAN_CODE_BITS];
    BitCount code_lengths_[SYMBOL_COUNT];

    void clear();
    bool assign_codes();

public:
    HTree();
    ~HTree();

    HTree(const HTree&) = delete;
    HTree& operator=(const HTree&) = delete;

    // Builds a deterministic tree from all 256 symbol frequencies.
    // An empty frequency table returns false.
    bool build(const Frequency frequencies[SYMBOL_COUNT]);

    const HNode* root() const;
    Frequency frequency(Symbol symbol) const;

    // The returned code remains valid until this tree is rebuilt or destroyed.
    bool get_code(Symbol symbol, const Bit*& bits, BitCount& bit_count) const;
};

}
