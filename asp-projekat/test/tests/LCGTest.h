#pragma once

#include "../ITest.h"

class LCGTest : public ITest
{
private:
    void run() const override;
    // LCG::next_int()
    static void next_int1();
    static void next_int2();
    static void next_int3();
    static void next_int4();
    static void next_int5();
    // LCG::next_double()
    // LCG::next_range()
};

