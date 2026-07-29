#pragma once

#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include "globals.hpp"
#include "utility.hpp"

extern LiquidCrystal_I2C display;
extern int16_t currentRotaryPos;
extern uint8_t currentIndex;
extern State currentState;
extern bool currentRotarySwitchState;

void taskMainMenuDisplay(void)
{
    char buf[100];
    sprintf(buf, "-> %s <-", stateToString((State)currentIndex));
    print_center_text_display(&display, PROJECT_NAME, 0);
    print_center_text_display(&display, buf, 1);
}
void taskGoToSelectedState(void)
{
    if (currentRotarySwitchState)
    {
        rotary.write(0);
        currentRotarySwitchState = false;
        currentState = (State)currentIndex;
    }
};

task mainmenuTasks[] = {
    {taskMainMenuDisplay, 250, 0},
    {taskGoToSelectedState, 250, 0}};

uint8_t mainmenuTasksLength = sizeof(mainmenuTasks) / sizeof(mainmenuTasks[0]);
