#include "main.h"



void disabled() {}
void initialize() {
    //start_autoselector();
    
    drive::init();
    lift::init();
    toggle::init();
    claw::init();
}

/*
CONTROL SCHEME:
Left bumpers: Cascade Operation
Right bumpers: intake/claw
B - Loading State/Scoring Toggle
Y - Ground Pickup/Scoring Toggle
A - Lift Hardstop Override
Up - Reset Wrist Position
Left - Reset Cascade Position
*/

void autonomous() {
    //skills();
    //one_pin_loader_side();
    test();

}


void opcontrol() {
    pros::Task drive_task(drive::control, TASK_PRIORITY_DEFAULT + 4);
    pros::Task lift_task(lift::control, TASK_PRIORITY_DEFAULT + 3);
    pros::Task claw_task(claw::control, TASK_PRIORITY_DEFAULT + 2);
    pros::Task toggle_task(toggle::control, TASK_PRIORITY_DEFAULT + 1);
    while (true) {
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)) {
        printf("X: %f, Y: %f, Theta: %f\n", drive::chassis.getPose().x, drive::chassis.getPose().y, drive::chassis.getPose().theta);
        }
        pros::delay(20);
    }
   
}