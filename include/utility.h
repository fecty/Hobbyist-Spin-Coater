#pragma once
#include <Arduino.h>
#include "definitions.h"

void print_pins()
{
    Serial.println("PIN DEFINITIONS\n");
    Serial.print("ROTARY CLK: D");
    Serial.println(ROTARY_CLK_PIN);

    Serial.print("ROTARY DT: D");
    Serial.println(ROTARY_DT_PIN);

    Serial.print("ROTARY SW: D");
    Serial.println(ROTARY_SW_PIN);

    Serial.print("PWM: D");
    Serial.println(PWM_PIN);

    Serial.print("IR: D");
    Serial.println(IR_PIN);

    Serial.print("BUZ: D");
    Serial.println(BUZ_PIN);

    Serial.print("EMERGENCY SWITCH: D");
    Serial.println(EMERGENCY_SWITCH_PIN);
}

void assign_pin_roles()
{
    pinMode(ROTARY_CLK_PIN, INPUT);
    pinMode(ROTARY_DT_PIN, INPUT);
    pinMode(ROTARY_SW_PIN, INPUT_PULLUP);

    pinMode(PWM_PIN, OUTPUT);
    pinMode(IR_PIN, INPUT);
    pinMode(BUZ_PIN, OUTPUT);
    pinMode(EMERGENCY_SWITCH_PIN, INPUT);
}