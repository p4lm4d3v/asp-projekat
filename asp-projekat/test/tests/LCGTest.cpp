#include "LCGTest.h"

#include <iostream>
#include <cassert>
#include <cmath>

#include "../../lcg/LCG.h"
#include "util/Util.h"

using std::cout;
using std::endl;
using std::fabs;

namespace {
    constexpr double EPS = 1e-12;
    bool approx_equal(const double a, const double b, const double eps = EPS) {
        return fabs(a - b) <= eps;
    }
}

void LCGTest::run() const
{
    cout << "Running " << this->count << " tests inside of LCGTest..." << endl;

    next_int1();
    next_int2();
    next_int3();
    next_int4();
    next_int5();

    next_double1();
    next_double2();
    next_double3();
    next_double4();
    next_double5();

    next_range1();
    next_range2();
    next_range3();
    next_range4();

    Util::print_green(" + All tests inside of LCGTest passed...");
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

// Checks the first 3 numbers after seed = 1 to verify
// normalization by M and deterministic sequence
void LCGTest::next_double1()
{
    LCG generator(1);
    assert(approx_equal(generator.next_double(), 1103527590.0 / LCG::M));
    assert(approx_equal(generator.next_double(), 377401575.0 / LCG::M));
    assert(approx_equal(generator.next_double(), 662824084.0 / LCG::M));
}

// Checks if next_double works with seed = 0
void LCGTest::next_double2()
{
    LCG generator(0);
    assert(approx_equal(generator.next_double(), 12345.0 / LCG::M));
    assert(approx_equal(generator.next_double(), 1406932606.0 / LCG::M));
}

// Checks if next_double works with the seed being the max boundary, seed = M - 1
void LCGTest::next_double3()
{
    LCG generator(2147483647ULL);
    assert(approx_equal(generator.next_double(), 1043980748.0 / LCG::M));
}

// Checks if two instances with the same seed produce the same double sequence
void LCGTest::next_double4()
{
    LCG generator1(67);
    LCG generator2(67);
    for (int i = 0; i < 100; i++) {
        assert(approx_equal(generator1.next_double(), generator2.next_double()));
    }
}

// Checks if every value is finite and in the range [0.0, 1.0)
void LCGTest::next_double5()
{
    LCG generator(1);
    for (int i = 0; i < 1000; i++) {
        const double value = generator.next_double();
        assert(!std::isnan(value) && !std::isinf(value));
        assert(value >= 0.0 && value < 1.0);
    }
}

// Checks that two generators with the same seed produce the exact same ranged sequence
void LCGTest::next_range1() {
    LCG generator1(1);
    LCG generator2(1);

    for (int i = 0; i < 100; i++) {
        assert(generator1.next_range(10, 50) == generator2.next_range(10, 50));
    }
}

// Checks that every generated value stays within the positive range [1, 6]
void LCGTest::next_range2() {
    LCG generator(42);
    for (int i = 0; i < 500; i++) {
        const uint64_t value = generator.next_range(1,6);
        assert(value >= 1 && value <= 6);
    }
}

// Checks single-value degenerate range where min == max
void LCGTest::next_range3() {
    LCG generator(123);
    for (int i = 0; i < 200; i++) {
        assert(generator.next_range(7,7) == 7);
    }
}

// Checks zero-seed behavior and boundary inclusion across repeated calls
void LCGTest::next_range4()
{
    LCG generator(0);
    for (int i = 0; i < 200; i++) {
        const auto value = generator.next_range(0, 1);
        assert(value == 0 || value == 1);
    }
}





