#include "game.h"

/* Clears the track's storage, then stores its two keys. */
void AnimTrack_Init(AnimTrack *track, u32 key0, u32 key1)
{
    Mem_Zero(track, 0x14);
    track->key0 = key0;
    track->key1 = key1;
}
