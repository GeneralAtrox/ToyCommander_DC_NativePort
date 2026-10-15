#include "game.h"

/* Stops all digital sound channels, retrying until the stop call reports success,
   then shuts down the sound manager and clears the ready flag. */
void Sound_Shutdown(void)
{
    s32 result;

    if (g_soundReady == 0) {
        return;
    }
    do {
        result = acDigiMultiStop(0xffffffffu, 0xffffffffu);
    } while (result == 0);
    amShutdown();
    g_soundReady = 0;
}
