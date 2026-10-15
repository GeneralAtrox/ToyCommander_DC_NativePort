#include "game.h"

/* Once per frame: stops a pad's vibration when its time is up and starts the queued request on each
 * controller that is ready. Returns 1 when no controller has a vibration unit. */
s32 Rumble_Update(void)
{
    s32 result;
    s32 i;
    RumblePort *port;
    u32 now;

    if (Rumble_DetectPorts() == 0) {
        return 1;
    }
    for (i = 0; i < RUMBLE_PORT_COUNT; i++) {
        port = &g_rumblePorts[i];
        result = port->port;
        now = g_gameTime;
        if (result == RUMBLE_PORT_NONE || port->start_time > now) {
            continue;
        }
        if (now > port->start_time + port->duration) {
            port->priority = 0;
            continue;
        }
        result = pdVibMxIsReady((u32)port->port);
        if (result != 0) {
            result = pdVibMxStart((u32)port->port, &port->param);
        }
    }
    return result;
}
