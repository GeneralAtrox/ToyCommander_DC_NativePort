#include "game.h"

/* Sets rumble->port to the first of the two maple units whose vibration pack is ready, or to RUMBLE_PORT_NONE.
 * Returns 1 when a unit was found. */
static u32 Rumble_FindPort(RumblePort *rumble, u32 first_unit, u32 second_unit)
{
    if (pdVibMxIsReady(first_unit) != 0) {
        rumble->port = (s32)first_unit;
        return 1u;
    }
    if (pdVibMxIsReady(second_unit) != 0) {
        rumble->port = (s32)second_unit;
        return 1u;
    }
    rumble->port = RUMBLE_PORT_NONE;
    return 0u;
}

/* Finds the vibration unit of each of the four controllers (maple ports 1/2, 7/8, 13/14, 19/20).
 * Returns how many were found. */
s32 Rumble_DetectPorts(void)
{
    RumblePort *ports = g_rumblePorts;
    s32 found = 0;

    if (Rumble_FindPort(&ports[0], 1u, 2u) != 0u) {
        found++;
    }
    if (Rumble_FindPort(&ports[1], 7u, 8u) != 0u) {
        found++;
    }
    if (Rumble_FindPort(&ports[2], 0x0du, 0x0eu) != 0u) {
        found++;
    }
    if (Rumble_FindPort(&ports[3], 0x13u, 0x14u) != 0u) {
        found++;
    }
    return found;
}
