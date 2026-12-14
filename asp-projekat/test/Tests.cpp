#include "Tests.h"

#include <iostream>

#include "tests/LCGTest.h"
#include "ITest.h"
#include "tests/CompressionTest.h"
#include "tests/PlayerTest.h"
#include "util/Util.h"

using std::cout;
using std::endl;
using std::size;


void Tests::run()
{
    ITest* tests[] = {
        new LCGTest(),
        new PlayerTest(),
        new CompressionTest()
    };
    constexpr int module_count = size(tests);
    int test_count = 0;
    for (const auto test : tests) {
        test_count += test->get_count();
    }

    cout << "Running " << test_count << " test(s) inside of " << module_count << " test module(s)..." << endl;

    for (auto & test : tests) {
        test->run();
        delete test;
    }

    Util::print_green(" + All tests passed!");
}
