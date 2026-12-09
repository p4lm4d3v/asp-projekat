#pragma once

#include "../ITest.h"

class LCGTest : public ITest {
public:
    LCGTest()
        : ITest(14) {
    }

private:
    void run() const override;

    // LCG::next_int()
    static void next_int1();

    static void next_int2();

    static void next_int3();

    static void next_int4();

    static void next_int5();

    // LCG::next_double()
    static void next_double1();

    static void next_double2();

    static void next_double3();

    static void next_double4();

    static void next_double5();

    // LCG::next_range()
    static void next_range1();

    static void next_range2();

    static void next_range3();

    static void next_range4();
};
