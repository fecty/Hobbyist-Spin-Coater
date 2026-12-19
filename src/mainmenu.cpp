#include "mainmenu.h"

#include "utility.h"

void taskMainMenuDisplay(void)
{
    char buf[100];
    sprintf(buf, "-> %s <-", stateToString((State)currentIndex));
    print_center_text_display(&display, PROJECT_NAME, 0);
    print_center_text_display(&display, buf, 1);
}

void taskGoToSelectedState(void)
{
    if (currentRotarySwitchState)
    {
        rotary.write(0);
        currentRotarySwitchState = false;
        currentState = (State)currentIndex;
    }
}

task mainmenuTasks[] = {
    {taskMainMenuDisplay, 250, 0},
    {taskGoToSelectedState, 250, 0}};

uint8_t mainmenuTasksLength = sizeof(mainmenuTasks) / sizeof(mainmenuTasks[0]);
