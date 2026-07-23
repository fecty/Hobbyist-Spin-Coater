#pragma once
#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include "globals.h"
#include "utility.h"

extern LiquidCrystal_I2C display;
extern uint8_t currentIndex;
extern State currentState;
extern Servo esc;

extern bool currentRotarySwitchState;

extern bool beginSpreading;
extern bool beginCoating;

extern bool spreadingComplete;
extern bool coatingComplete;

extern uint8_t rampRate;
extern uint16_t spreadingSignal;
extern uint16_t coatingSignal;
extern uint16_t coatingTimeSec;

static uint32_t coatingStartMillis = 0;

void taskStartDisplay(void)
{
    print_center_text_display(&display, "Spin Process", 0);
}

void taskProcessProfile(void)
{
    if (!beginSpreading && !spreadingComplete)
    {
        // Step 1: wait for user to confirm start of spreading
        print_center_text_display(&display, "Begin Spreading", 1);

        if (currentRotarySwitchState)
        {
            beginSpreading = true;
            currentRotarySwitchState = false;
        }
    }
    else if (beginSpreading && !spreadingComplete)
    {
        // Step 2: spreading in progress
        print_center_text_display(&display, "Spreading...", 1);
        esc.writeMicroseconds(spreadingSignal);

        if (currentRotarySwitchState)
        {
            spreadingComplete = true;
            currentRotarySwitchState = false;
            // esc.writeMicroseconds(MIN_SIGNAL); // idle the esc between phases

        }
    }
    else if (spreadingComplete && !beginCoating && !coatingComplete)
    {
        // Step 3: wait for user to confirm start of coating
        print_center_text_display(&display, "Begin Coating", 1);

        if (currentRotarySwitchState)
        {
            beginCoating = true;
            currentRotarySwitchState = false;
            coatingStartMillis = millis();
            delay(100);

        }
    }
    else if (beginCoating && !coatingComplete)
    {
        // Step 4: coating in progress — ends after coatingTimeSec,
        // or early if the user presses the switch
        print_center_text_display(&display, "Coating...", 1);
        esc.writeMicroseconds(coatingSignal);

        bool timeElapsed = (millis() - coatingStartMillis) >= ((uint32_t)coatingTimeSec * 1000UL);

        if (currentRotarySwitchState || timeElapsed)
        {
            coatingComplete = true;
            currentRotarySwitchState = false;
            esc.writeMicroseconds(MIN_SIGNAL);
        }
    }

    if (spreadingComplete && coatingComplete)
    {
        currentState = MainMenu;
        print_center_text_display(&display, "Completed!", 0);
        delay(500);

        // reset for the next run
        beginSpreading = false;
        beginCoating = false;
        spreadingComplete = false;
        coatingComplete = false;
    }
}

task startTasks[] = {{taskStartDisplay, 100, 0},
                     {taskProcessProfile, 100, 0}};

uint8_t startTasksLength = sizeof(startTasks) / sizeof(startTasks[0]);