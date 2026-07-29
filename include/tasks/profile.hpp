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
extern int16_t currentRotaryPos;
extern Encoder rotary;

extern uint8_t rampRate;
extern uint16_t spreadingSignal;
extern uint16_t coatingSignal;
extern uint16_t coatingTimeSec;

extern uint32_t lastRotarySwitchTime;

extern bool rampRateTaken;
extern bool spreadingSignalTaken;
extern bool coatingSignalTaken;
extern bool coatingTimeSecTaken;

// currentRotaryPos = rotary.read() / 2 * -1, so the exact inverse is -2 * pos.
// Using an even raw count keeps the round trip exact (no truncation).
static inline void pinRotaryPosTo(int16_t pos)
{
    rotary.write(-2 * (int32_t)pos);
    currentRotaryPos = pos; // reflect immediately so this same tick sees the corrected value
}

void taskProfileDisplay(void)
{
    char buf[100];
    print_center_text_display(&display, "Spin Profile", 0);

    if (!rampRateTaken)
    {
        sprintf(buf, "Ramp Rate: %d", rampRate);
        print_center_text_display(&display, buf, 1);
    }
    else if (!spreadingSignalTaken)
    {
        sprintf(buf, "Spread PWM: %d", spreadingSignal);
        print_center_text_display(&display, buf, 1);
    }
    else if (!coatingSignalTaken)
    {
        sprintf(buf, "Coat PWM: %d", coatingSignal);
        print_center_text_display(&display, buf, 1);
    }
    else if (!coatingTimeSecTaken)
    {
        sprintf(buf, "Coat Time: %d", coatingTimeSec);
        print_center_text_display(&display, buf, 1);
    }
    else
    {
        display.clear();
    }
}

void taskTakeInputs()
{
    if (!rampRateTaken)
    {
        rampRate = constrain(currentRotaryPos, 2, 50);

        // Re-pin the encoder only once the knob has actually run past the bound,
        // and pin it to the SAME bound value (not a different scale/sign).
        if (currentRotaryPos < 2)
            pinRotaryPosTo(2);
        else if (currentRotaryPos > 50)
            pinRotaryPosTo(50);

        if (currentRotarySwitchState)
        {
            rampRateTaken = true;
            currentRotarySwitchState = false;
            rotary.write(0);
            currentRotaryPos = 0;
        }
    }
    else if (!spreadingSignalTaken)
    {
        spreadingSignal = constrain(MIN_SIGNAL + (currentRotaryPos * 5), MIN_SIGNAL + 50, MIN_SIGNAL + 500);

        if (currentRotaryPos < 10)
            pinRotaryPosTo(10);
        else if (currentRotaryPos > 100) // 100 * 5 == 500, the top of the range
            pinRotaryPosTo(100);

        if (currentRotarySwitchState)
        {
            spreadingSignalTaken = true;
            currentRotarySwitchState = false;
            rotary.write(0);
            currentRotaryPos = 0;
        }
    }
    else if (!coatingSignalTaken)
    {
        const int16_t maxPos = (MAX_SIGNAL - MIN_SIGNAL - 100) / 5;

        coatingSignal = constrain(MIN_SIGNAL + 100 + (currentRotaryPos * 5), MIN_SIGNAL + 100, MAX_SIGNAL);

        if (currentRotaryPos < 0)
            pinRotaryPosTo(0);
        else if (currentRotaryPos > maxPos)
            pinRotaryPosTo(maxPos);

        if (currentRotarySwitchState)
        {
            coatingSignalTaken = true;
            currentRotarySwitchState = false;
            rotary.write(0);
            currentRotaryPos = 0;
        }
    }
    else if (!coatingTimeSecTaken)
    {
        coatingTimeSec = constrain(currentRotaryPos, 5, 50);

        if (currentRotaryPos < 5)
            pinRotaryPosTo(5);
        else if (currentRotaryPos > 50)
            pinRotaryPosTo(50);

        if (currentRotarySwitchState)
        {
            coatingTimeSecTaken = true;
            currentRotarySwitchState = false;
            rotary.write(0);
            currentRotaryPos = 0;
        }
    }

    if (rampRateTaken && spreadingSignalTaken && coatingSignalTaken && coatingTimeSecTaken)
    {
        print_center_text_display(&display, "Spin Profile", 0);
        print_center_text_display(&display, "Profile Set!", 1);

        char buf[200];
        sprintf(buf, "Ramp Rate: %d, Spread Signal: %d, Coating Signal: %d, Coating Time: %d",
                rampRate, spreadingSignal, coatingSignal, coatingTimeSec);
        Serial.println(buf);

        rampRateTaken = false;
        spreadingSignalTaken = false;
        coatingSignalTaken = false;
        coatingTimeSecTaken = false;
        currentState = MainMenu;
        delay(500);
    }
}

task profileTasks[] = {{taskProfileDisplay, 100, 0},
                       {taskTakeInputs, 100, 0}};

uint8_t profileTasksLength = sizeof(profileTasks) / sizeof(profileTasks[0]);