#include "InputChoiceEnumTest.h"

#include <cassert>
#include <iostream>

#include "util/Util.h"
using std::cout, std::endl;

#include "../../game/Game.h"

void InputChoiceEnumTest::run() const {
    cout << "Running " << this->count << " tests inside of InputChoiceEnumTest..." << endl;

    parse_input_choice1();

    Util::print_green(" + All tests inside of InputChoiceEnumTest passed...");
}

void InputChoiceEnumTest::parse_input_choice1() {
    assert(parse_input_choice(0) == InputChoice::Exit);
    assert(parse_input_choice(1) == InputChoice::Play);
    assert(parse_input_choice(2) == InputChoice::Save);
    assert(parse_input_choice(3) == InputChoice::Load);
    assert(parse_input_choice(4) == InputChoice::ContinueRewind);
    assert(parse_input_choice(5) == InputChoice::Analyze);
    for (int i = -10; i <= 10; i++) {
        if (i < 0 || i > 5) assert(parse_input_choice(i) == InputChoice::None);
    }
}
