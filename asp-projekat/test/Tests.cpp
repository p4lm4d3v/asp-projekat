#include "Tests.h"

#include <iostream>

#include "tests/LCGTest.h"
#include "ITest.h"

using std::cout;
using std::endl;
using std::size;


void Tests::run()
{
    ITest* tests[] = {
        new LCGTest()
    };

    cout << "Running " << size(tests) << " test module(s)..." << endl;

    for (auto & test : tests) {
        test->run();
        delete test;
    }

    cout << " + All tests passed!" << endl;
}
