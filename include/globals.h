#pragma once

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