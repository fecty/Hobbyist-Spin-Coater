#pragma once

#include <Arduino.h>
#include <Encoder.h>
#include <Encoder.h>
#include "globals.h" // if currentRotaryPos is defined there

extern Encoder rotary;           // declare external object
extern int16_t currentRotaryPos; // declare external variable
extern uint8_t currentIndex;

extern bool currentRotarySwitchState;
extern uint32_t lastRotarySwitchTime;

void update_rotary_position(void)
{
    int val = rotary.read();
    currentRotaryPos = val / 2 * -1;
    currentIndex = ((currentRotaryPos % STATE_COUNT) + STATE_COUNT) % STATE_COUNT;
    // -inf to +inf -> -5 to 5 -> 0 to 10 -> 0 to 5
}

void get_rotary_sw_high(void) // Must be manually changed to false
{
    bool val = digitalRead(ROTARY_SW_PIN);
    if (!val)
        currentRotarySwitchState = true;
    lastRotarySwitchTime = millis();
}

task generalTasks[] = {
    {update_rotary_position, 10, 0},
    {get_rotary_sw_high, 100, 0},

};
uint8_t generalTasksLength = sizeof(generalTasks) / sizeof(generalTasks[0]);