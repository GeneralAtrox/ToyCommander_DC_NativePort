#include "game.h"

/* Nonzero when the game has a track request pending (request.id is not CDDA_NO_TRACK). */
s32 Cdda_HasRequest(void)
{
    s32 requested_id;

    requested_id = g_cdda.request.id;
    if (requested_id == CDDA_NO_TRACK) {
        return 0;
    }
    return 1;
}
