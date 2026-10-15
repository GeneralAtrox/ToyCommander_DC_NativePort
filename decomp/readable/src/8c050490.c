#include "game.h"

/* Appends value to the track's array, growing it by 8 entries when full. Returns the index it was stored at. */
s32 AnimTrack_AddValue(AnimTrack *track, u32 value)
{
    u32 index;

    if (track->count == track->capacity) {
        u32 new_capacity = track->capacity + 8;
        u32 *new_values = (u32 *)Mem_AllocAligned(new_capacity * 4);

        Mem_Zero(new_values, new_capacity * 4);
        if (track->values != NULL) {
            Mem_Copy(new_values, track->values, track->count * 4);
            Mem_FreeAligned(track->values);
        }
        track->values = new_values;
        track->capacity = new_capacity;
    }

    index = track->count;
    track->values[index] = value;
    track->count = index + 1;
    return (s32)index;
}
