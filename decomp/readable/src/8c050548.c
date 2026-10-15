#include "game.h"

/* Appends a copy of *track to list. When the item array is full it grows by ANIM_GROW_STEP items, copying the
 * old items across. Returns the index of the new item. */
s32 AnimTrackList_Add(AnimTrackList *list, const AnimTrack *track)
{
    /* Guest size of one AnimTrack (0x14 bytes, see types.h). */
    const u32 item_size = 0x14;
    AnimTrack *grown;
    AnimTrack *dst;

    if (list->count >= list->capacity) {
        grown = (AnimTrack *)Mem_AllocAligned((list->capacity + ANIM_GROW_STEP) * item_size);
        Mem_Zero(grown, (list->capacity + ANIM_GROW_STEP) * item_size);
        if (list->items != NULL) {
            Mem_Copy(grown, list->items, list->count * item_size);
            Mem_FreeAligned(list->items);
        }
        list->items = grown;
        list->capacity += ANIM_GROW_STEP;
    }

    list->count += 1;
    dst = (AnimTrack *)((u8 *)list->items + (list->count - 1) * item_size);
    dst->key0 = track->key0;
    dst->key1 = track->key1;
    dst->count = track->count;
    dst->capacity = track->capacity;
    dst->values = track->values;

    /* Read the count again: the item copy may overlap the list header. */
    return (s32)(list->count - 1);
}
