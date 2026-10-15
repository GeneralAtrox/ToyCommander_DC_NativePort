#include "game.h"

/* Stops the rumble motors of every viewport's controller port, one call per viewport. */
void Rumble_StopAll(void)
{
    s32 i;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Rumble_Start(g_viewports[i].port, 0u, 0u, 0u, 0x63);
    }
}
