#include "game.h"

/* Runs one frame of the main loop by handing the frame function to App_RunFrame. */
void App_RunFrameEntry(AppFrameFn frame)
{
    (void)App_RunFrame(frame);
}
