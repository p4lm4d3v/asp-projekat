#pragma once

#include "../ITest.h"

class LCGTest : ITest
{
private:
	static void run() const override;
	// LCG::next_int() 
	static void next_int1() const;
	static void next_int2() const;
	static void next_int3() const;
	static void next_int4() const;
	static void next_int5() const;
	// LCG::next_double() 
	// LCG::next_range() 
};

