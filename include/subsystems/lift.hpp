#pragma once
#include "main.h"

namespace lift {
    void move (double target_pos, double timeout);
    void init ();
    void control ();
    void startup();
    extern pros::MotorGroup motors;
}
namespace claw {
    void init();
    void control();
    extern pros::Motor claw_motor;
}

extern pros::Controller master;