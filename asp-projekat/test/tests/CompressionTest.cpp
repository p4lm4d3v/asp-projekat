
#include "CompressionTest.h"

#include <cassert>
#include <iostream>

#include "../../application/compression/decoding/Encoder.h"
#include "../../application/compression/encoding/Decoding.h"
#include "util/Util.h"

using std::cout;
using std::endl;

namespace {
    void test_round_trip(
        const compression::Byte* original,
        const compression::Size original_size
    ) {
        compression::Frequency frequencies[compression::SYMBOL_COUNT]{};

        compression::Byte* compressed = nullptr;
        compression::Size compressed_size = 0;

        const bool encoded = compression::Encoder::encode_block(
            original,
            original_size,
            frequencies,
            compressed,
            compressed_size
        );

        assert(encoded);

        compression::Byte* decompressed =
            original_size > 0
                ? new compression::Byte[original_size]
                : nullptr;

        const bool decoded = compression::Decoder::decode_block(
            frequencies,
            compressed,
            compressed_size,
            decompressed,
            original_size
        );

        assert(decoded);

        for (compression::Size i = 0; i < original_size; i++) {
            assert(original[i] == decompressed[i]);
        }

        delete[] compressed;
        delete[] decompressed;
    }
}

void CompressionTest::run() const {
    cout << "Running " << this->count
         << " tests inside of CompressionTest..." << endl;

    repeated_symbols();
    mixed_symbols();
    all_symbols();
    empty_input();

    Util::print_green(" + All tests inside of CompressionTest passed...");
}

// Checks encoding and decoding when only one symbol is present
void CompressionTest::repeated_symbols() {
    constexpr compression::Byte original[] = {
        'A', 'A', 'A', 'A', 'A',
        'A', 'A', 'A', 'A', 'A'
    };

    test_round_trip(original, sizeof(original));
}

// Checks encoding and decoding with different symbol frequencies
void CompressionTest::mixed_symbols() {
    constexpr compression::Byte original[] = {
        'U', 'D', 'L', 'R', '.',
        'U', 'U', 'U', 'D', 'D',
        'L', 'L', 'L', 'L', 'L'
    };

    test_round_trip(original, sizeof(original));
}

// Checks encoding and decoding with all possible byte values
void CompressionTest::all_symbols() {
    compression::Byte original[compression::SYMBOL_COUNT]{};

    for (compression::Size i = 0; i < compression::SYMBOL_COUNT; i++) {
        original[i] = static_cast<compression::Byte>(i);
    }

    test_round_trip(original, compression::SYMBOL_COUNT);
}

// Checks handling of an empty input block
void CompressionTest::empty_input() {
    test_round_trip(nullptr, 0);
}
