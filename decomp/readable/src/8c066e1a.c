#include "game.h"

/* Stops the vibration on one controller's rumble port and clears its running request. */
void Rumble_Stop(s32 index)
{
    RumblePort *port = &g_rumblePorts[index];

    port->duration = 0;
    port->start_time = 0;
    port->priority = 0;
    pdVibMxStop((u32)port->port);
}
