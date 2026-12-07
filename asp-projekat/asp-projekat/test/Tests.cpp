#include "Tests.h"

#include <iostream>
using std::cout;
using std::endl;
using std::size;

#include "ITest.h"
#include "tests/LCGTest.h"

void Tests::run()
{
	ITest* tests[] = {
		new LCGTest()
	};

	cout << "Running " << size(tests) << "test modules..." << endl;

	for (int i = 0; i < size(tests); i++) {
		tests[i]->run();
		delete tests[i];
	}

	cout << "All tests passed!" << endl;
}
