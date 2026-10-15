#include "game.h"

/* Enters the main loop: hands the frame callback to App_MainLoop, which runs it. */
void App_MainLoopEntry(AppFrameFn frame)
{
    App_MainLoop(frame);
}
