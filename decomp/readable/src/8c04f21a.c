#include "game.h"

/* Runs one pass of the main loop: updates the clock, polls the app state, and calls the frame function while
 * frames are enabled. Returns 1 when the loop should end, otherwise 0. */
s32 App_RunFrame(AppFrameFn frame)
{
    s32 running;
    s32 frameResult;

    Clock_Update();
    running = App_PollRunning();
    if (running == 0) {
        return 1;
    }
    if (frame == 0 || g_appFramesOn == 0) {
        return 0;
    }
    frameResult = frame(running);
    if (frameResult != 1) {
        return 0;
    }
    return 1;
}
