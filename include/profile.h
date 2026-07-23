#pragma once
#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include "globals.h"
#include "utility.h"

extern LiquidCrystal_I2C display;
extern uint8_t currentIndex;
extern State currentState;
extern bool currentRotarySwitchState;
extern int16_t currentRotaryPos;

extern uint8_t rampRate;
extern uint16_t spreadingSignal;
extern uint16_t coatingSignal;
extern uint16_t coatingTimeSec;

extern uint32_t lastRotarySwitchTime;

extern bool rampRateTaken;
extern bool spreadingSignalTaken;
extern bool coatingSignalTaken;
extern bool coatingTimeSecTaken;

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

        rampRate = constrain(currentRotaryPos, 0, 50);
        if (currentRotarySwitchState)
        {
            rampRateTaken = true;
            currentRotarySwitchState = false;
            rotary.write(0);
            delay(100);
        }
    }
    else if (!spreadingSignalTaken)
    {

        spreadingSignal = constrain(MIN_SIGNAL + (currentRotaryPos * 5), MIN_SIGNAL, MIN_SIGNAL + 100);
        if (currentRotarySwitchState)
        {
            spreadingSignalTaken = true;
            currentRotarySwitchState = false;
            rotary.write(0);
            delay(100);
        }
    }
    else if (!coatingSignalTaken)
    {
        coatingSignal = constrain(MIN_SIGNAL + 100 + (currentRotaryPos * 5), MIN_SIGNAL + 100, MAX_SIGNAL);
        if (currentRotarySwitchState)
        {
            coatingSignalTaken = true;
            currentRotarySwitchState = false;
            rotary.write(0);
            delay(100);
        }
    }
    else if (!coatingTimeSecTaken)
    {

        coatingTimeSec = constrain(currentRotaryPos, 5, 50);
        if (currentRotarySwitchState)
        {
            coatingTimeSecTaken = true;
            currentRotarySwitchState = false;
            rotary.write(0);
            delay(100);
        }
    }

    if (rampRateTaken && spreadingSignalTaken && coatingSignalTaken && coatingTimeSecTaken)
    {
        print_center_text_display(&display, "Spin Profile", 0);
        print_center_text_display(&display, "Profile Set!", 1);
        rampRateTaken = false;
        spreadingSignalTaken = false;
        coatingSignalTaken = false;
        coatingTimeSecTaken = false;
        char buf[200];
        sprintf(buf, "Ramp Rate: %d, Spread Signal: %d, Coating Signal: %d, Coating Time: %d", rampRate, spreadingSignal, coatingSignal, coatingTimeSec);
        Serial.println(buf);
        currentState = MainMenu;
        delay(500);
    }
}

task profileTasks[] = {{taskProfileDisplay, 100, 0},
                       {taskTakeInputs, 100, 0}};

uint8_t profileTasksLength = sizeof(profileTasks) / sizeof(profileTasks[0]);