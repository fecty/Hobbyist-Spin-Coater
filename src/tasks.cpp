#include "tasks.h"

static const uint32_t DEBOUNCE_MS = 50;

void update_rotary_position(void)
{
    int val = rotary.read();
    currentRotaryPos = val / 2 * -1;
    currentIndex = ((currentRotaryPos % STATE_COUNT) + STATE_COUNT) % STATE_COUNT;
}

void get_rotary_sw_high(void)
{
    static bool lastRawReading = HIGH;
    static bool armed = true;

    bool rawReading = digitalRead(ROTARY_SW_PIN);

    if (rawReading != lastRawReading)
    {
        lastRotarySwitchTime = millis();
        lastRawReading = rawReading;
    }

    if ((millis() - lastRotarySwitchTime) >= DEBOUNCE_MS)
    {
        bool pressed = !rawReading;

        if (pressed && armed)
        {
            currentRotarySwitchState = true;
            armed = false;
        }
        else if (!pressed)
        {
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
