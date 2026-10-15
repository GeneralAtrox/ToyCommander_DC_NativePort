#include "game.h"

/* Allocates a zeroed track list (12 guest bytes: count, capacity, items) and
 * fills it from every record of the animation via AnimTrackList_CollectEvent. */
AnimTrackList *Anim_BuildTrackList(AnimFile *anim)
{
    AnimTrackList *list;

    list = (AnimTrackList *)Mem_AllocAligned(12);
    Mem_Zero(list, 12);
    Anim_ForEachRecord(anim, (AnimRecordFn)AnimTrackList_CollectEvent, list);
    return list;
}
