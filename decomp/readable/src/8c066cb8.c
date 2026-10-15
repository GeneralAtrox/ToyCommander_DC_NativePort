#include "game.h"

/* Queues a vibration on the controller's rumble port. A request with a lower priority than the running one is
 * ignored (returns 1). Otherwise the port takes the new request, and if no rumble delay is pending the
 * vibration is started now. Returns 0 only when the vibration unit is missing or refuses the start. */
s32 Rumble_Start(s32 index, s32 power, s32 freq, u32 duration, s32 priority)
{
    RumblePort *port;
    s32 ready;

    port = &g_rumblePorts[index];
    if (priority < port->priority) {
        return 1;
    }

    port->param.unit = RUMBLE_VIB_UNIT;
    port->param.flag = 0;
    port->param.power = (s8)power;
    port->param.freq = (u8)freq;
    port->param.inc = 0;
    port->start_time = g_gameTime + g_rumbleDelay;
    port->duration = duration;
    port->priority = priority;

    if (g_rumbleDelay != 0) {
        return 1;
    }

    ready = pdVibMxIsReady((u32)port->port);
    if (ready == 0) {
        return 0;
    }

    if (pdVibMxStart((u32)port->port, &port->param) != 0) {
        return 0;
    }
    return 1;
}
