#pragma once
#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include "globals.h"
#include "utility.h"

extern LiquidCrystal_I2C display;
extern uint8_t currentIndex;
extern State currentState;

void taskCalibrateDisplay(void)
{
    currentState = MainMenu;
    display.clear();
    char buf[100];
    print_center_text_display(&display, "Calibrate...", 0);
    delay(2000);
}

task calibrateTasks[] = {taskCalibrateDisplay, 100, 0};

uint8_t calibrateTasksLength = sizeof(calibrateTasks) / sizeof(calibrateTasks[0]);