#include "game.h"

/* Stops music by stopping CD-DA playback. */
void Music_Stop(void)
{
    Cdda_Stop();
}
