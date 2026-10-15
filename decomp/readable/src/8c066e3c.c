#include "game.h"

/* Stops rumble on all four controller ports, in port order. */
void Rumble_StopPorts(void)
{
    s32 port;

    for (port = 0; port < 4; port++) {
        Rumble_Stop(port);
    }
}
