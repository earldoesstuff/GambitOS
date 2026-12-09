#include "main.h"
#include "subsystems/lift.hpp"

namespace toggle {
    pros::Motor toggle_motor({7});
    const double toggle_error = 2.5;
    const double once_position = 90;
    const double twice_position = 180;

    void once(double timeout) {
        toggle::toggle_motor.set_zero_position(0);
        float error;
        uint32_t time = pros::millis();
        do {
            float current_pos = lift::motors.get_position();
            error = twice_position - current_pos;
            toggle::toggle_motor.move_voltage(12000);
            pros::delay(10);
        } while ((std::fabs(error) > toggle_error) && (pros::millis() - time <= timeout));
        lift::motors.brake();
    }

    void twice(double timeout) {
        toggle::toggle_motor.set_zero_position(0);
        float error;
        uint32_t time = pros::millis();
        do {
            float current_pos = lift::motors.get_position();
            error = once_position - current_pos;
            toggle::toggle_motor.move_voltage(12000);
            pros::delay(10);
        } while ((std::fabs(error) > toggle_error) && (pros::millis() - time <= timeout));
        lift::motors.brake();
    }
    

    void init() {
        toggle::toggle_motor.set_zero_position(0);
    }
    
    
    void manual_control() {
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
            toggle::once(1000);
        }
        else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
            toggle::twice(2000);
        }
    }
    void control() {
        while (true) {
            toggle::manual_control();
        pros::delay(10);
        }
    }
}