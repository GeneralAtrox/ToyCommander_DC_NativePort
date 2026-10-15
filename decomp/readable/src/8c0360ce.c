#include "game.h"

/* The TrackState flags (TRACK_*) are the first word of the track; SplineTrack does not declare them. */
static u32 Track_Flags(const SplineTrack *track)
{
    return *(const u32 *)((const u8 *)track + 0x04);
}

/* Spline speed of a unit on kind 10, 11 or 12: throttle times the kind's speed. Reversing uses the back speed;
 * kind 11 stops instead. */
static f32 Unit_TrackSpeed(const UnitExt *unit, s32 kind, f32 throttle)
{
    if (kind == 11) {
        if (0.0f > throttle) {
            return 0.0f;
        }
        return throttle * unit->k11_speed;
    }
    if (kind == 10) {
        if (0.0f > throttle) {
            return throttle * unit->k10_speed_back;
        }
        return throttle * unit->k10_speed_fwd;
    }
    if (0.0f > throttle) {
        return throttle * unit->k12_speed_back;
    }
    return throttle * unit->k12_speed_fwd;
}

/* Runs an entity's spline track for one frame. Returns 0 when the track is not enabled. */
s32 Entity_UpdateTrack(Entity *e)
{
    SplineTrack *track;
    UnitExt *unit;
    f32 throttle;
    s32 kind;

    track = (SplineTrack *)&e->motion;
    if ((Track_Flags(track) & TRACK_ENABLED) == 0u) {
        return 0;
    }

    if ((Track_Flags(track) & TRACK_DONE) == 0u) {
        SplineTrack_Update(e, track, (Transform *)e->body);
    } else {
        Entity_SyncTrackBodyFlag(e);
    }

    if ((Track_Flags(track) & TRACK_SPLINE) == 0u) {
        return 1;
    }

    if ((e->state_flags & ENTITY_STATE_HALTED_A) != 0u && (Track_Flags(track) & TRACK_KEEP_SPEED) == 0u) {
        unit = e->ext.unit;
        throttle = unit->throttle.value;
        kind = e->desc->kind;
        if (kind == 10 || kind == 11 || kind == 12) {
            track->spline.speed = Unit_TrackSpeed(unit, kind, throttle);
        }
    }

    Spline_MoveEntity(e, track, 0.0f, sh4_fr(5));

    if (track->spline.speed != 0.0f) {
        e->event_flags |= ENTITY_EVENT_DRIVEN;
    }
    return 1;
}
