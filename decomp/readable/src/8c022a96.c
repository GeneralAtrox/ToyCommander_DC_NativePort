#include "game.h"

/* Stores the timeout and arms it: a non-zero ms makes the next menu wait start the timer. */
void Menu_SetTimeout(s32 ms)
{
    g_menuTimeoutAt = (u32)ms;
    g_menuTimeout = (u32)ms;
    g_menuFlags &= ~MENU_FLAG_TIMEOUT_RUNNING;
    if (ms != 0) {
        g_menuFlags |= MENU_FLAG_TIMEOUT_START;
    }
}
