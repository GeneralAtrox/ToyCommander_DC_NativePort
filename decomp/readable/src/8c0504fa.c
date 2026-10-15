#include "game.h"

/* Frees every track's values, then the track array, then the list header. Null is ignored. */
void AnimTrackList_Free(AnimTrackList *list)
{
    u32 i;

    if (list == 0) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        AnimTrack_FreeValues(&list->items[i]);
    }
    if (list->items != 0) {
        Mem_FreeAligned(list->items);
    }
    Mem_FreeAligned(list);
}
