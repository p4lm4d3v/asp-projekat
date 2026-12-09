#pragma once
#include "test/ITest.h"

class PlayerTest : public ITest {
public:
    PlayerTest()
        : ITest(12) {
    }

private:
    void run() const override;

    // Initial state
    static void initial_state();

    // Activation
    static void activation();

    static void no_activation();

    static void deactivation();

    static void no_deactivation();

    // Action generation
    static void generate_stay();

    static void generate_left();

    static void generate_right();

    static void generate_up();

    static void generate_down();

    // Repeating
    static void repeat_previous_action();

    // Recording
    static void record_actions();
};
