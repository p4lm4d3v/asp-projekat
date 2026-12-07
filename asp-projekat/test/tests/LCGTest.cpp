#include "LCGTest.h"

#include <iostream>
#include <cassert>

#include "../../lcg/LCG.h"

using std::cout;
using std::endl;


void LCGTest::run() const
{
    int test_count = 5;
    cout << "Running " << test_count << " tests inside of LCGTest..." << endl;

    next_int1();
    next_int2();
    next_int3();
    next_int4();
    next_int5();

    cout << " + All tests inside of LCGTest passed..." << endl;
}

// Checks the first 3 numbers after the seed to see
// if the math checks out and the formula is deterministic
void LCGTest::next_int1()
{
    LCG generator(1);
    assert(generator.next_int() == 1103527590ULL);
    assert(generator.next_int() == 377401575ULL);
    assert(generator.next_int() == 662824084ULL);
}

// Cheks if the LCG works with the seed = 0
void LCGTest::next_int2()
{
    LCG generator(0);
    assert(generator.next_int() == 12345ULL);
    assert(generator.next_int() == 1406932606ULL);
}

// Cheks if the LCG works with the seed being the max boundary, seed = M - 1
void LCGTest::next_int3()
{
    LCG generator(2147483647ULL);
    assert(generator.next_int() == 1043980748ULL);
}

// Cheks if two instance with the same seed behave the same way
void LCGTest::next_int4()
{
    LCG generator1(67);
    LCG generator2(67);
    for (int i = 0; i < 100; i++) {
        assert(generator1.next_int() == generator2.next_int());
    }
}

// Cheks if every value is in the range [0, M - 1]
void LCGTest::next_int5()
{
    LCG generator(1);
    for (int i = 0; i < 1000; i++) {
        assert(generator.next_int() < 2147483648ULL);
    }
}
