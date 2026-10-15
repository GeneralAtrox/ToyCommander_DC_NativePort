#include "game.h"

/* Per-frame update of a kind 12 unit: nothing runs unless the unit is running. */
void Unit_UpdateKind12(Entity *e, s32 clear_hits, f32 step)
{
    if (Entity_IsRunning(e) == 0) {
        return;
    }
    if (clear_hits != 0) {
        Entity_ClearHitRefs(e);
    }
    sh4_set_r(14, sh4_r(14));
    Entity_UpdateLinks(e);
    (void)Entity_UpdateTrack(e);
    Unit_ApplyTrackThrottle(e);
    Entity_UpdateAnim(e);
    Entity_ApplyAimJoints(e);
    Unit_UpdateRollAndTilt(e, (s32)(e->state_flags & ENTITY_STATE_HOLD_TILT));
    Unit_AnimateTreads(e, step);
    Unit_SpinWheels(e);
    Unit_SpinRotors(e);
    Entity_UpdateZones(e);
}
