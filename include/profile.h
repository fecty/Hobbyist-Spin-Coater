#pragma once
#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include "globals.h"
#include "utility.h"

extern LiquidCrystal_I2C display;
extern uint8_t currentIndex;
extern State currentState;

void taskProfileDisplay(void)
{
    currentState = MainMenu;

    char buf[100];
    print_center_text_display(&display, "Edit Profile", 0);
    delay(2000);
}

task profileTasks[] = {taskProfileDisplay, 100, 0};

uint8_t profileTasksLength = sizeof(profileTasks) / sizeof(profileTasks[0]);