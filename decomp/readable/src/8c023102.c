#include "game.h"

/* Returns the current CD-DA track request; the result of Cdda_GetRequest is passed straight through. */
s32 Music_GetTrack(void)
{
    return Cdda_GetRequest();
}
