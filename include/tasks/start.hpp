#pragma once
#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include "globals.hpp"
#include "utility.hpp"

extern LiquidCrystal_I2C display;
extern uint8_t currentIndex;
extern State currentState;
extern Servo esc;

extern bool currentRotarySwitchState;

extern uint8_t rampRate;
extern uint16_t spreadingSignal;
extern uint16_t coatingSignal;
extern uint16_t coatingTimeSec;

extern ProcessStage stage;
extern ProcessStage lastPrintedStage; // forces the first serial print

extern uint16_t currentEscSignal;
extern uint32_t coatingStartMillis;

// Steps currentEscSignal toward target by rampRate us per tick (task runs every 100ms).
// Returns true once the target has been reached.
static bool rampSignalTo(uint16_t target)
{
    uint8_t step = (rampRate == 0) ? 1 : rampRate; // never let a 0 rampRate stall the ramp forever

    if (currentEscSignal < target)
        currentEscSignal = min((uint16_t)(currentEscSignal + step), target);
    else if (currentEscSignal > target)
        currentEscSignal = max((int32_t)(currentEscSignal - step), (int32_t)target);

    esc.writeMicroseconds(currentEscSignal);
    return currentEscSignal == target;
}

void taskStartDisplay(void)
{
    print_center_text_display(&display, "Spin Process", 0);
}

void taskProcessProfile(void)
{
    char buf[64];

    switch (stage)
    {
    case WAIT_BEGIN_SPREAD:
        print_center_text_display(&display, "Begin Spreading", 1);

        if (currentRotarySwitchState)
        {
            currentRotarySwitchState = false;
            stage = RAMP_TO_SPREAD;
        }
        break;

    case RAMP_TO_SPREAD:
        sprintf(buf, "Ramp Up: %d", currentEscSignal);
        print_center_text_display(&display, buf, 1);

        if (rampSignalTo(spreadingSignal))
            stage = SPREADING;
        break;

    case SPREADING:
        sprintf(buf, "Spread PWM: %d", spreadingSignal);
        print_center_text_display(&display, buf, 1);
        esc.writeMicroseconds(currentEscSignal);

        if (currentRotarySwitchState)
        {
            // single click jumps straight from spreading into the coating ramp
            currentRotarySwitchState = false;
            stage = RAMP_TO_COAT;
        }
        break;

    case RAMP_TO_COAT:
        sprintf(buf, "Ramp: %d", currentEscSignal);
        print_center_text_display(&display, buf, 1);

        if (rampSignalTo(coatingSignal))
        {
            coatingStartMillis = millis();
            stage = COATING;
        }
        break;

    case COATING:
    {
        esc.writeMicroseconds(currentEscSignal);

        uint32_t elapsedSec = (millis() - coatingStartMillis) / 1000UL;
        int16_t remaining = (int16_t)coatingTimeSec - (int16_t)elapsedSec;
        if (remaining < 0)
            remaining = 0;

        sprintf(buf, "Coat: %ds left", remaining);
        print_center_text_display(&display, buf, 1);

        if (remaining <= 0 || currentRotarySwitchState)
        {
            currentRotarySwitchState = false;
            stage = RAMP_DOWN;
        }
        break;
    }

    case RAMP_DOWN:
        sprintf(buf, "Ramp Down: %d", currentEscSignal);
        print_center_text_display(&display, buf, 1);

        if (rampSignalTo(MIN_SIGNAL))
            stage = PROCESS_DONE;
        break;

    case PROCESS_DONE:
        print_center_text_display(&display, "Completed!", 1);
        currentState = MainMenu;
        break;
    }

    // --- serial logging: only on stage transitions, never every tick ---
    // if (stage != lastPrintedStage)
    // {
    //     Serial.print("[Profile] -> ");
    //     switch (stage)
    //     {
    //     case WAIT_BEGIN_SPREAD:
    //         Serial.println("WAIT_BEGIN_SPREAD");
    //         break;
    //     case RAMP_TO_SPREAD:
    //         Serial.println("RAMP_TO_SPREAD");
    //         break;
    //     case SPREADING:
    //         Serial.print("SPREADING (signal=");
    //         Serial.print(spreadingSignal);
    //         Serial.println(")");
    //         break;
    //     case RAMP_TO_COAT:
    //         Serial.println("RAMP_TO_COAT");
    //         break;
    //     case COATING:
    //         Serial.print("COATING (signal=");
    //         Serial.print(coatingSignal);
    //         Serial.print(", time=");
    //         Serial.print(coatingTimeSec);
    //         Serial.println("s)");
    //         break;
    //     case RAMP_DOWN:
    //         Serial.println("RAMP_DOWN");
    //         break;
    //     case PROCESS_DONE:
    //         Serial.print("DONE (rampRate=");
    //         Serial.print(rampRate);
    //         Serial.print(", spread=");
    //         Serial.print(spreadingSignal);
    //         Serial.print(", coat=");
    //         Serial.print(coatingSignal);
    //         Serial.print(", time=");
    //         Serial.print(coatingTimeSec);
    //         Serial.println("s)");
    //         break;
    //     }
    //     lastPrintedStage = stage;
    // }

    // reset for the next run once the DONE transition has been logged
    if (stage == PROCESS_DONE)
    {
        stage = WAIT_BEGIN_SPREAD;
        currentEscSignal = MIN_SIGNAL;
        lastPrintedStage = (ProcessStage)0xFF;
        currentState = MainMenu;
        delay(500);
    }
}

task startTasks[] = {
    {taskStartDisplay, 100, 0},
    {taskProcessProfile, 100, 0}};

uint8_t startTasksLength = sizeof(startTasks) / sizeof(startTasks[0]);