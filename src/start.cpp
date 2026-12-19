#include "start.h"

#include "utility.h"

static bool rampSignalTo(uint16_t target)
{
    uint8_t step = (rampRate == 0) ? 1 : rampRate;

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
