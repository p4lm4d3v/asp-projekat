#pragma once

#include <cstddef>
#include <cstdint>

namespace compression {
    using Bit = bool;
    using Byte = uint8_t;
    using Symbol = uint8_t;
    using Frequency = uint64_t;
    using BitCount = uint16_t;
    using Size = std::size_t;

    constexpr Size SYMBOL_COUNT = 256;
    constexpr Size MAX_HUFFMAN_NODES = SYMBOL_COUNT * 2 - 1;
    // A Huffman tree with 256 leaves can have a maximum depth of 255.
    constexpr Size MAX_HUFFMAN_CODE_BITS = SYMBOL_COUNT - 1;
}
