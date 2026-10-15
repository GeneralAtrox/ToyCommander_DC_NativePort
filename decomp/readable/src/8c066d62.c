#include "game.h"

/* Loads a rumble preset into a controller's port and starts it. A request below the running priority is
 * dropped (returns 1). While g_rumbleDelay is set the vibration waits for Rumble_Update. Returns 0 only
 * when the vibration unit is ready but the start call fails. */
s32 Rumble_StartPreset(s32 index, s32 preset, s32 priority)
{
    RumblePort *port;
    const RumblePreset *source;
    s32 ready;

    port = &g_rumblePorts[index];
    if (port->priority > priority) {
        return 1;
    }

    source = &g_rumblePresets[preset];
    port->param = source->param;
    port->duration = source->duration;
    port->start_time = g_gameTime + g_rumbleDelay;
    port->priority = priority;
    if (g_rumbleDelay != 0u) {
        return 1;
    }

    ready = pdVibMxIsReady(port->port);
    if (ready == 0) {
        return 0;
    }
    if (pdVibMxStart(port->port, &port->param) != 0) {
        return 0;
    }
    return 1;
}
