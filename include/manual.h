#pragma once

#include "globals.h"

void taskManualDisplay(void);
void taskCalculateThrottle(void);
void taskRunMotor(void);
void taskReturnToMainMenu(void);

extern task manualTasks[];
extern uint8_t manualTasksLength;