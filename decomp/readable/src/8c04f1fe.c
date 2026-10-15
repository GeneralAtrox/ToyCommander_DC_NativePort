#include "game.h"

/* Per-frame idle step: updates the clock, and exits the app when it is no longer running. */
s32 App_Idle(void)
{
    s32 running;

    Clock_Update();
    running = App_PollRunning();
    if (running == 0)
    {
        App_Exit(0);
    }
    return 0;
}
