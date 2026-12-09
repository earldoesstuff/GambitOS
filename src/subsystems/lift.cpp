#include "main.h"
#include "subsystems/lift.hpp"
#include <chrono>
#include <thread>


pros::Controller master(pros::E_CONTROLLER_MASTER);

namespace lift {
/*--------------------------DECLARATIONS---------------------------*/  
    pros::MotorGroup motors({1, -10});

    const double cascade_error = 2.5; //tune
    bool lift_override = false;


/*-----------------CASCADE PID-----------------------*/
    void move(double target_pos, double timeout) {
        float error;
        double direction;
        uint32_t time = pros::millis();
        do {
            float current_pos = lift::motors.get_position();
            error = target_pos - current_pos;
            if (lift::motors.get_position() > target_pos) {
                direction = -0.5;
            }
            else {
                direction = 1;
            }
            lift::motors.move_voltage((direction * 12000));
            pros::delay(10);
        } while ((std::fabs(error) > cascade_error) && (pros::millis() - time <= timeout));
        lift::motors.brake();
    }

/*------------MANUAL CASCADE---------------*/
    void manual_cascade() {
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
            lift::motors.move_voltage(12000);
        }
        else if ((master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) && (lift_override == true)) {
            lift::motors.move_voltage(-9000);
        }
        else if (motors.get_position() < 10) {
            lift::motors.move_voltage(0);
        }
        else {
            lift::motors.brake();
        }      
        if ((motors.get_position() > 0) || (master.get_digital(pros::E_CONTROLLER_DIGITAL_A))) {
            lift_override = true;
            pros::delay(10);
        }
        else {
            lift_override = false;
            pros::delay(10);
        }
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
            lift::motors.set_zero_position_all(0);
        }
    }

    void startup() {
        lift::motors.move_voltage(2000);
        pros::delay(500);
        lift::motors.set_zero_position_all(0);
    }

/*--------------INITIALIZE-----------------*/
    void init() {
        lift::motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
        lift::motors.set_zero_position_all(0);
        lift::motors.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
    }

/*------------------LIFT CONTROL---------------------*/
    void control() {
        while (true) {
            manual_cascade();
        pros::delay(10);
        }
    }

}

namespace claw {
    pros::Motor claw_motor({-8});


    void init() {
        claw::claw_motor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    }
    
    void manual_control() {
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
            claw::claw_motor.move_voltage(-12000);
            pros::delay(10);
        }
        else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
            claw::claw_motor.move_voltage(12000);
            pros::delay(10);
        }
        else {
            claw::claw_motor.move_voltage(3000);
            pros::delay(10);
        }
    }
    void control() {
        while (true) {
            claw::manual_control();
        pros::delay(10);
        }
    }
}

