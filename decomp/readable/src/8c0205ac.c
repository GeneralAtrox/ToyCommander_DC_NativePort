#include "game.h"

/* Starts entity_id's track at the point labelled label in track path_id. path_id -1 means the entity's own track.
 * A spline track is handed to Entity_StartSplineTrack with TRACK_FLAG_2 passed on; any other track starts with Entity_StartTrack. */
void Entity_JumpToTrackLabel(s32 entity_id, s32 path_id, s32 label)
{
    GameWorld *world;
    s32 entity_index;
    Entity *entity;
    s32 track_id;
    s32 label_pc;
    u32 flags;

    if (entity_id == ENTITY_NONE || path_id == 0 || label == 0) {
        return;
    }

    entity_index = entity_id;
    if (entity_index == ENTITY_SELF) {
        entity_index = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entity_index - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }
    /* The track word (TrackState.flags) is the flags word of the entity's motion block. */
    if ((ENTITY_MOTION(entity)->flags & TRACK_ENABLED) == 0) {
        return;
    }

    track_id = path_id;
    if (track_id == -1) {
        track_id = ENTITY_MOTION(entity)->script_id;
    }

    label_pc = Track_FindLabel(track_id, label);
    if (label_pc == -1) {
        return;
    }

    flags = ENTITY_MOTION(entity)->flags;
    if ((flags & TRACK_SPLINE) != 0) {
        Entity_StartSplineTrack(entity_index, track_id, label_pc, flags & TRACK_FLAG_2);
        return;
    }
    Entity_StartTrack(entity_index, track_id, label_pc);
}
