#pragma once
#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include "globals.hpp"
#include "utility.hpp"

extern LiquidCrystal_I2C display;
extern uint8_t currentIndex;
extern State currentState;
extern bool currentRotarySwitchState;
extern Servo esc;

int throttle = MIN_SIGNAL;

void taskManualDisplay(void)
{
    // currentState = MainMenu;
    char buf[100];
    sprintf(buf, "Signal: %d", throttle);
    print_center_text_display(&display, "Manual Mode", 0);
    print_center_text_display(&display, buf, 1);

    // delay(2000);
}

void taskCalculateThrottle(void)
{
    throttle = constrain(MIN_SIGNAL + (currentRotaryPos * MANUAL_STEPSIZE), MIN_SIGNAL, MAX_SIGNAL);
}

void taskRunMotor(void)
{
    esc.writeMicroseconds(throttle);
}

void taskReturnToMainMenu(void)
{
    if (currentRotarySwitchState)
    {
        rotary.write(0);
        esc.writeMicroseconds(MIN_SIGNAL);
        currentRotarySwitchState = false;
        currentState = MainMenu;

    }
};

task manualTasks[] = {
    {taskManualDisplay, 250, 0},
    {taskReturnToMainMenu, 250, 0},
    {taskCalculateThrottle, 10, 0},
    {taskRunMotor, 100, 0},

};

uint8_t manualTasksLength = sizeof(manualTasks) / sizeof(manualTasks[0]);