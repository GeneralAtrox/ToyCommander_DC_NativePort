#include "game.h"

/* Returns the index of the first track whose key0 and key1 both match, or -1. */
s32 AnimTrackList_Find(const AnimTrackList *list, u32 key1, u32 key0)
{
    const AnimTrack *items;
    u32 index;

    for (index = 0; index < list->count; index++) {
        items = list->items;
        if (items[index].key1 == key1 && items[index].key0 == key0) {
            return (s32)index;
        }
    }
    return -1;
}
