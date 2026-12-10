#pragma once
#include "main.h"


namespace toggle {
    void once(double timeout);
    void twice(double timeout);
    void control();
    void init();
    extern pros::Motor toggle_motor;
}