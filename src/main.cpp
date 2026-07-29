#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Encoder.h>
#include <Servo.h>

// User defined headers
#include "globals.hpp"
#include "utility.hpp"

// Tasks
#include "tasks/tasks.hpp"
#include "tasks/mainmenu.hpp"
#include "tasks/start.hpp"
#include "tasks/profile.hpp"
#include "tasks/calibrate.hpp"
#include "tasks/manual.hpp"

Encoder rotary(ROTARY_CLK_PIN,
               ROTARY_DT_PIN);
LiquidCrystal_I2C display(DISPLAY_ADDR,
                          DISPLAY_COLS,
                          DISPLAY_ROWS);
Servo esc;

State currentState = MainMenu;
State lastState = MainMenu;
// ---------------------------------------------------- //
int16_t currentRotaryPos = 0;
int16_t lastRotaryPos = -999;

bool currentRotarySwitchState = false;
bool lastRotarySwitchState = true;
uint32_t lastRotarySwitchTime = 0;

uint8_t currentIndex = 0;
uint8_t lastIndex = 0;

uint8_t rampRate = 5;
uint16_t spreadingSignal = MIN_SIGNAL + 50;
uint16_t coatingSignal = MIN_SIGNAL + 200;
uint16_t coatingTimeSec = 5;

bool rampRateTaken = false;
bool spreadingSignalTaken = false;
bool coatingSignalTaken = false;
bool coatingTimeSecTaken = false;

bool beginSpreading = false;
bool beginCoating = false;

bool spreadingComplete = false;
bool coatingComplete = false;

ProcessStage stage = WAIT_BEGIN_SPREAD;
ProcessStage lastPrintedStage = (ProcessStage)0xFF; // forces the first serial print

uint16_t currentEscSignal = MIN_SIGNAL;
uint32_t coatingStartMillis = 0;

CalibrateStage calStage = CAL_INTRO;
uint32_t calStageStartMillis = 0;

// How long to hold MAX/MIN before the ESC has reliably sampled it.
// Most ESCs beep to confirm within this window; adjust to match yours.
const uint32_t CAL_MAX_HOLD_MS = 3000;
const uint32_t CAL_MIN_HOLD_MS = 3000;

void setup()
{
    Serial.begin(BAUD_RATE);

    // Assign Pin Roles
    assign_pin_roles();
    // Display setup
    display.init();
    display.backlight();
    // ESC setup
    esc.attach(PWM_PIN, MIN_SIGNAL, MAX_SIGNAL);
    esc.writeMicroseconds(MIN_SIGNAL);

    print_serial_info();
    print_center_text_display(&display, "Spin Coater", 0);
    print_center_text_display(&display, "@fecty/github", 1);
    delay(1000);
    display.clear();
};

void loop()
{
    uint32_t now = millis();

    for (int i = 0; i < generalTasksLength; i++)
    {
        if (now - generalTasks[i].last_ms >= generalTasks[i].interval_ms)
        {
            generalTasks[i].run();
            generalTasks[i].last_ms = now;
        }
    }

    switch (currentState)
    {

    case MainMenu:
        if (PRINT_STATE)
            Serial.println("Main Menu");
        for (int i = 0; i < mainmenuTasksLength; i++)
        {
            if (now - mainmenuTasks[i].last_ms >= mainmenuTasks[i].interval_ms)
            {
                mainmenuTasks[i].run();
                mainmenuTasks[i].last_ms = now;
            }
        }

        break;

    case Start:

        if (PRINT_STATE)
            Serial.println("Start");
        for (int i = 0; i < startTasksLength; i++)
        {
            if (now - startTasks[i].last_ms >= startTasks[i].interval_ms)
            {
                startTasks[i].run();
                startTasks[i].last_ms = now;
            }
        }

        break;

    case Profile:
        if (PRINT_STATE)
            Serial.println("Profile Mode");
        for (int i = 0; i < profileTasksLength; i++)
        {
            if (now - profileTasks[i].last_ms >= profileTasks[i].interval_ms)
            {
                profileTasks[i].run();
                profileTasks[i].last_ms = now;
            }
        }

        break;

    case Calibrate:
        if (PRINT_STATE)
            Serial.println("Calibration Mode");
        for (int i = 0; i < calibrateTasksLength; i++)
        {
            if (now - calibrateTasks[i].last_ms >= calibrateTasks[i].interval_ms)
            {
                calibrateTasks[i].run();
                calibrateTasks[i].last_ms = now;
            }
        }

        break;

    case Manual:
        if (PRINT_STATE)
            Serial.println("Manual Mode");
        for (int i = 0; i < manualTasksLength; i++)
        {
            if (now - manualTasks[i].last_ms >= manualTasks[i].interval_ms)
            {
                manualTasks[i].run();
                manualTasks[i].last_ms = now;
            }
        }

        break;

    default:
        Serial.println("Unknown State");
        print_center_text_display(&display, "Unknown State, 0");
    }

    // ----------------------------------------- //
    char buf[100];
    if (currentState != lastState)
    {
        sprintf(buf, "Current State: %s", stateToString(currentState));
        Serial.println(buf);
        lastState = currentState;
    }

    if (currentRotaryPos != lastRotaryPos)
    {
        lastRotaryPos = currentRotaryPos;
        sprintf(buf, "Rotary position: %d", currentRotaryPos);
        Serial.println(buf);
    }

    if (currentRotarySwitchState != lastRotarySwitchState)
    {
        lastRotarySwitchState = currentRotarySwitchState;
        sprintf(buf, "Switch State: %d", currentRotarySwitchState);
        Serial.println(buf);
    }
};
