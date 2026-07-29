#pragma once
#include <Arduino.h>
#include "globals.hpp"

const char *stateToString(State s) noexcept
{
    switch (s)
    {
    case MainMenu:
        return "Main Menu";
    case Start:
        return "Start";
    case Profile:
        return "Profile";
    case Calibrate:
        return "Calibrate";
    case Manual:
        return "Manual";

    default:
        return "UNKNOWN";
    }
}

void print_serial_info()
{
    char buf[500];

    sprintf(buf,
            "BAUDRATE: %lu\n\n"
            "PIN DEFINITIONS\n\n"
            "ROTARY CLK: D%d\n"
            "ROTARY DT: D%d\n"
            "ROTARY SW: D%d\n"
            "PWM: D%d\n"
            "IR: D%d\n"
            "BUZ: D%d\n"
            "EMERGENCY SWITCH: D%d",
            BAUD_RATE, ROTARY_CLK_PIN, ROTARY_DT_PIN, ROTARY_SW_PIN, PWM_PIN, IR_PIN, BUZ_PIN, EMERGENCY_SWITCH_PIN);
    Serial.println(buf);
}


void assign_pin_roles()
{
    pinMode(ROTARY_CLK_PIN, INPUT);
    pinMode(ROTARY_DT_PIN, INPUT);
    pinMode(ROTARY_SW_PIN, INPUT_PULLUP);

    pinMode(PWM_PIN, OUTPUT);
    pinMode(IR_PIN, INPUT);
    pinMode(BUZ_PIN, OUTPUT);
    pinMode(EMERGENCY_SWITCH_PIN, INPUT);
}




bool print_center_text_display(LiquidCrystal_I2C *display, const char str[], int row = 0)
{
    if (row < 0 || row >= DISPLAY_ROWS)
        return false;

    int len = strlen(str);
    if (len > DISPLAY_COLS)
        len = DISPLAY_COLS; // truncate if too long

    int spaces = (DISPLAY_COLS - len) / 2;

    // 1. Clear the row
    display->setCursor(0, row);
    for (int i = 0; i < DISPLAY_COLS; i++)
    {
        display->print(' ');
    }

    // 2. Print centered text
    display->setCursor(spaces, row);
    for (int i = 0; i < len; i++)
    {
        display->print(str[i]);
    }

    return true;
}
