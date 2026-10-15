#include "game.h"

/* Per-frame update of a kind-11 unit: links, track, animation, aim joints, treads, wheels, roll, rotors and zones.
 * Does nothing unless the entity is running. */
void Unit_UpdateKind11(Entity *e, s32 clear_hits, f32 step)
{
    if (!Entity_IsRunning(e)) {
        return;
    }
    if (clear_hits != 0) {
        Entity_ClearHitRefs(e);
    }

    sh4_set_r(14, sh4_r(14));
    Entity_UpdateLinks(e);
    Entity_UpdateTrack(e);
    Unit_ApplyTrackThrottle(e);
    Entity_UpdateAnim(e);
    Entity_ApplyAimJoints(e);
    Unit_AnimateTreads(e, step);
    Unit_SpinWheels(e);
    Unit_UpdateRoll(e, (s32)(e->state_flags & ENTITY_STATE_HOLD_TILT));
    Unit_SpinRotors(e);
    Entity_UpdateZones(e);
}
