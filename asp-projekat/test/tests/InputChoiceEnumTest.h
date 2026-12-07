#pragma once

#include "../ITest.h"

class InputChoiceEnumTest : public ITest
{
public:
    InputChoiceEnumTest() : ITest(1) {};
private:
    void run() const override;
    static void parse_input_choice1();
};

