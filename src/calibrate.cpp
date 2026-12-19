#include "calibrate.h"

#include "utility.h"

void taskCalibrateDisplay(void)
{
    char buf[100];

    switch (calStage)
    {
    case CAL_INTRO:
        print_center_text_display(&display, "Calibrate ESC", 0);
        print_center_text_display(&display, "Click to start", 1);

        if (currentRotarySwitchState)
        {
            currentRotarySwitchState = false;
            calStage = CAL_SEND_MAX;
            calStageStartMillis = millis();
        }
        break;

    case CAL_SEND_MAX:
        esc.writeMicroseconds(MAX_SIGNAL);
        print_center_text_display(&display, "Calibrate ESC", 0);
        print_center_text_display(&display, "Sending MAX...", 1);
        calStageStartMillis = millis();
        calStage = CAL_WAIT_MAX;
        break;

    case CAL_WAIT_MAX:
    {
        esc.writeMicroseconds(MAX_SIGNAL);
        uint32_t remaining = CAL_MAX_HOLD_MS - min((uint32_t)(millis() - calStageStartMillis), CAL_MAX_HOLD_MS);
        sprintf(buf, "Hold MAX: %lus", (remaining / 1000UL) + 1);
        print_center_text_display(&display, buf, 1);

        if (millis() - calStageStartMillis >= CAL_MAX_HOLD_MS)
            calStage = CAL_SEND_MIN;
        break;
    }

    case CAL_SEND_MIN:
        esc.writeMicroseconds(MIN_SIGNAL);
        print_center_text_display(&display, "Calibrate ESC", 0);
        print_center_text_display(&display, "Sending MIN...", 1);
        calStageStartMillis = millis();
        calStage = CAL_WAIT_MIN;
        break;

    case CAL_WAIT_MIN:
    {
        esc.writeMicroseconds(MIN_SIGNAL);
        uint32_t remaining = CAL_MIN_HOLD_MS - min((uint32_t)(millis() - calStageStartMillis), CAL_MIN_HOLD_MS);
        sprintf(buf, "Hold MIN: %lus", (remaining / 1000UL) + 1);
        print_center_text_display(&display, buf, 1);

        if (millis() - calStageStartMillis >= CAL_MIN_HOLD_MS)
            calStage = CAL_DONE;
        break;
    }

    case CAL_DONE:
        esc.writeMicroseconds(MIN_SIGNAL);
        print_center_text_display(&display, "Calibrate ESC", 0);
        print_center_text_display(&display, "Calibrated!", 1);

        currentState = MainMenu;
        calStage = CAL_INTRO;
        break;
    }
}

task calibrateTasks[] = {{taskCalibrateDisplay, 100, 0}};
uint8_t calibrateTasksLength = sizeof(calibrateTasks) / sizeof(calibrateTasks[0]);
