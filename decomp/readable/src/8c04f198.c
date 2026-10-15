#include "game.h"

/* One pass of the main loop's app poll: refresh input and drive status, then
   OR in the exit-poll callback's request bits. Returns the app's running flag. */
s32 App_PollRunning(void)
{
    ExitPollFn exitPoll;
    u32 request;

    g_padsPolled = 0;
    Mouse_Update();
    Gd_RefreshDriveStatB();

    exitPoll = g_exitPollFn;
    if (exitPoll != 0) {
        request = exitPoll();
        g_exitRequest |= request;
    }

    return (s32)g_appRunning;
}
