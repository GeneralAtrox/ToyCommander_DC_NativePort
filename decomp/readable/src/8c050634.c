#include "game.h"

/* Adds a record's value to the list's track for its key pair, creating the track when there is none. */
s32 AnimTrackList_CollectEvent(AnimFile *unused_anim, u32 unused_block, const u32 *record, AnimTrackList *list)
{
    AnimTrack track;
    u32 kind;
    u32 key0;
    u32 key1;
    s32 index;

    (void)unused_anim;
    (void)unused_block;

    kind = record[0];
    if (kind != 0xcau && kind != 0xc8u) {
        return 1;
    }

    key0 = record[1];
    key1 = (kind != 0xcau) ? 1u : 0u;
    index = AnimTrackList_Find(list, key1, key0);
    if (index == -1) {
        key1 = (record[0] != 0xcau) ? 1u : 0u;
        Mem_Zero(&track, 0x14);
        track.key0 = record[1];
        track.key1 = key1;
        index = AnimTrackList_Add(list, &track);
    }

    AnimTrack_AddValue(list->items + (u32)index, (u32)(uintptr_t)(record + 1));
    return 1;
}
