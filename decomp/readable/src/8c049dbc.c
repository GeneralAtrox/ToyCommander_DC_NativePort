#include "game.h"

/* Requests a pause of the CD audio track. Does nothing unless Cdda_Init enabled CDDA;
 * Cdda_Update then makes the drive follow the request. */
void Cdda_Pause(void)
{
    if (g_cdda.enabled != 0u) {
        g_cdda.request.paused = 1u;
    }
}
