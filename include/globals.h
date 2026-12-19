#pragma once

#include <Arduino.h>
#include <Encoder.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Rotary
#define ROTARY_CLK_PIN 3
#define ROTARY_DT_PIN 4
#define ROTARY_SW_PIN 10

#define PWM_PIN 9              // BLDC PWM
#define IR_PIN 2               // IR Sensor
#define BUZ_PIN 5              // BUZZER
#define EMERGENCY_SWITCH_PIN 6 // SWITCH

#define BAUD_RATE 115200

#define DISPLAY_ADDR 0x27
#define DISPLAY_COLS 16
#define DISPLAY_ROWS 2
#define PROJECT_NAME "SPIN COATER"

#define MAX_SIGNAL 2000
#define MIN_SIGNAL 1000
#define MANUAL_STEPSIZE 10

#define PRINT_STATE false
struct task
{
    void (*run)(void);
    uint32_t interval_ms;
    uint32_t last_ms;
};
enum State
{
    MainMenu,
    Start,
    Profile,
    Calibrate,
    Manual,
    STATE_COUNT
};

enum ProcessStage : uint8_t
{
    WAIT_BEGIN_SPREAD,
    RAMP_TO_SPREAD,
    SPREADING,
    RAMP_TO_COAT,
    COATING,
    RAMP_DOWN,
    PROCESS_DONE
};

enum CalibrateStage : uint8_t
{
    CAL_INTRO,
    CAL_SEND_MAX,
    CAL_WAIT_MAX,
    CAL_SEND_MIN,
    CAL_WAIT_MIN,
    CAL_DONE
};

extern Encoder rotary;
extern LiquidCrystal_I2C display;
extern Servo esc;

extern State currentState;
extern State lastState;
extern int16_t currentRotaryPos;
extern int16_t lastRotaryPos;
extern bool currentRotarySwitchState;
extern bool lastRotarySwitchState;
extern uint32_t lastRotarySwitchTime;
extern uint8_t currentIndex;
extern uint8_t lastIndex;

extern uint8_t rampRate;
extern uint16_t spreadingSignal;
extern uint16_t coatingSignal;
extern uint16_t coatingTimeSec;
extern bool rampRateTaken;
extern bool spreadingSignalTaken;
extern bool coatingSignalTaken;
extern bool coatingTimeSecTaken;

extern bool beginSpreading;
extern bool beginCoating;
extern bool spreadingComplete;
extern bool coatingComplete;
extern ProcessStage stage;
extern ProcessStage lastPrintedStage;
extern uint16_t currentEscSignal;
extern uint32_t coatingStartMillis;

extern CalibrateStage calStage;
extern uint32_t calStageStartMillis;
extern const uint32_t CAL_MAX_HOLD_MS;
extern const uint32_t CAL_MIN_HOLD_MS;