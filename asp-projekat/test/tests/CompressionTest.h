
#pragma once

#include "../ITest.h"

class CompressionTest : public ITest {
public:
    CompressionTest()
        : ITest(4) {
    }

private:
    void run() const override;

    // Encoding and decoding
    static void repeated_symbols();

    static void mixed_symbols();

    static void all_symbols();

    static void empty_input();
};
