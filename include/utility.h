#pragma once

#include <LiquidCrystal_I2C.h>

#include "globals.h"

const char *stateToString(State s);
void print_serial_info(void);
void assign_pin_roles(void);
bool print_center_text_display(LiquidCrystal_I2C *display, const char str[], int row = 0);
