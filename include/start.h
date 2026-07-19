#pragma once
#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include "globals.h"
#include "utility.h"

extern LiquidCrystal_I2C display;
extern uint8_t currentIndex;
extern State currentState;

void taskStartDisplay(void)
{
    currentState = MainMenu;
    display.clear();
    char buf[100];
    print_center_text_display(&display, "Process...", 0);
    delay(2000);
}

task startTasks[] = {taskStartDisplay, 100, 0};

uint8_t startTasksLength = sizeof(startTasks) / sizeof(startTasks[0]);