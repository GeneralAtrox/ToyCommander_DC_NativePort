#include "game.h"

/* Starts CD audio playback of the given track. */
void Music_Play(s32 track)
{
    Cdda_Play(track);
}
