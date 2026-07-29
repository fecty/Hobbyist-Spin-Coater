#pragma once

#include <Arduino.h>
#include <Encoder.h>
#include "globals.hpp" // if currentRotaryPos is defined there

extern Encoder rotary;           // declare external object
extern int16_t currentRotaryPos; // declare external variable
extern uint8_t currentIndex;

extern bool currentRotarySwitchState;
extern bool lastRotarySwitchState;
extern uint32_t lastRotarySwitchTime;

static const uint32_t DEBOUNCE_MS = 50;

void update_rotary_position(void)
{
    int val = rotary.read();
    currentRotaryPos = val / 2 * -1;
    currentIndex = ((currentRotaryPos % STATE_COUNT) + STATE_COUNT) % STATE_COUNT;
    // -inf to +inf -> -5 to 5 -> 0 to 10 -> 0 to 5
}

void get_rotary_sw_high(void) // consumers must manually clear currentRotarySwitchState back to false
{
    static bool lastRawReading = HIGH; // raw, unfiltered pin state from the previous call
    static bool armed = true;          // true only once the switch has been seen released

    bool rawReading = digitalRead(ROTARY_SW_PIN);

    // Any change in the raw reading restarts the debounce timer —
    // this is what filters out electrical bounce/noise on press or release.
    if (rawReading != lastRawReading)
    {
        lastRotarySwitchTime = millis();
        lastRawReading = rawReading;
    }

    // Only trust the reading once it's been stable for DEBOUNCE_MS.
    if ((millis() - lastRotarySwitchTime) >= DEBOUNCE_MS)
    {
        bool pressed = !rawReading; // active-low: LOW means pressed

        if (pressed && armed)
        {
            // Genuine new press: fire exactly once, then disarm until released.
            currentRotarySwitchState = true;
            armed = false;
        }
        else if (!pressed)
        {
            // Switch confirmed released — re-arm so the next press can register.
            armed = true;
        }
    }

    lastRotarySwitchState = currentRotarySwitchState;
}

task generalTasks[] = {
    {update_rotary_position, 10, 0},
    {get_rotary_sw_high, 20, 0},

};
uint8_t generalTasksLength = sizeof(generalTasks) / sizeof(generalTasks[0]);