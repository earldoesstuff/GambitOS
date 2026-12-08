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
    void open();
    void close();
    void intake();
    void control();
    extern pros::Motor claw_motor;
}
namespace toggle {
    void once();
    void twice();
    void control();
    extern pros::Motor toggle_motor;
}
extern pros::Controller master;