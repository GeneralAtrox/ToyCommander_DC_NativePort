#include "game.h"

/* Runs one idle/input frame and latches the movie-abort flag on START or exit request. */
s32 Movie_PollAbort(void)
{
    InputHookFn inputHook;
    PadSlot *pad;

    App_Idle();
    inputHook = g_inputHookFn;
    if (inputHook != 0) {
        inputHook(0);
    }
    Pad_PollAll();
    pad = g_pad;
    if ((pad->pressed & PAD_START) != 0 || g_exitRequest != 0) {
        g_movieAborted = 1;
    }
    return (s32)g_movieAborted;
}
