#include "game.h"

/* Frees the value array of a track. A track without a value array is left unchanged. */
void AnimTrack_FreeValues(AnimTrack *track)
{
    u32 *values;

    if (track == NULL) {
        return;
    }
    values = track->values;
    if (values == NULL) {
        return;
    }
    Mem_FreeAligned(values);
}
