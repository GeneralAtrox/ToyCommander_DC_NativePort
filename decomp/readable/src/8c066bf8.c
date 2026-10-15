#include "game.h"

/* Asks the vibration library whether the pad port of this controller's rumble state is ready. */
void Rumble_CheckPort(s32 index)
{
    RumblePort *rumble = &g_rumblePorts[index];

    pdVibMxIsReady((u32)rumble->port);
}
