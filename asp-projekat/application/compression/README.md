# Compression module

This module implements block-based Huffman encoding and decoding. It does not
implement the complete save-file format yet.

## Types

`types.h` defines semantic aliases used throughout the module:

- `Bit` — a single binary value (`bool`)
- `Byte` — an 8-bit storage unit
- `Symbol` — an 8-bit Huffman symbol
- `Frequency` — a symbol frequency
- `BitCount` — a Huffman code length
- `Size` — an array/memory size (`std::size_t`)

## CMake

Add these source files to the executable:

```cmake
application/compression/bit-rw/BitReader.cpp
application/compression/bit-rw/BitWriter.cpp
application/compression/tree/HNode.cpp
application/compression/tree/HTree.cpp
application/compression/decoding/Encoder.cpp
application/compression/encoding/Decoder.cpp
```

Adjust the prefix if you place this directory somewhere else.

## Example

```cpp
#include "application/compression/decoding/Encoder.h"
#include "application/compression/encoding/Decoding.h"

#include <cassert>

void test_compression() {
    const compression::Byte input[] = { 'A', 'B', 'A', 'C', 'A', 'B' };

    compression::Frequency frequencies[compression::SYMBOL_COUNT]{};
    compression::Byte* compressed = nullptr;
    compression::Size compressed_size = 0;

    const bool encoded = compression::Encoder::encode_block(
        input, sizeof(input), frequencies, compressed, compressed_size
    );
    assert(encoded);

    compression::Byte decoded[sizeof(input)]{};
    const bool decoded_ok = compression::Decoder::decode_block(
        frequencies, compressed, compressed_size, decoded, sizeof(decoded)
    );
    assert(decoded_ok);

    for (compression::Size i = 0; i < sizeof(input); ++i)
        assert(input[i] == decoded[i]);

    delete[] compressed;
}
```

## Notes

- `Encoder` and `Decoder` operate on one block at a time.
- The caller owns the encoded buffer returned by `Encoder` and must `delete[]` it.
- The decoder writes into a caller-provided output buffer.
- The Huffman tree is deterministic: equal frequencies are resolved by node
  creation order.
- No STL containers, `std::nothrow`, or `noexcept` are used.
- Dynamic allocation uses ordinary `new[]`; allocation failure therefore
  propagates as `std::bad_alloc`.
