#include "game.h"

/* Per-frame update of a kind 10 unit: links, track, animation and aim joints, then the gun pitch (when a
 * controller drives the unit), the steered wheels, the treads and the spun wheels, then its zones. */
void Unit_UpdateKind10(Entity *e, s32 clear_hits, f32 step)
{
    UnitExt *unit;

    if (!Entity_IsRunning(e)) {
        return;
    }
    unit = ENTITY_UNIT(e);

    if (clear_hits != 0) {
        Entity_ClearHitRefs(e);
    }

    /* r14 is runtime state the callee reads: pass its entry value through */
    sh4_set_r(14, sh4_r(14));
    Entity_UpdateLinks(e);
    Entity_UpdateTrack(e);
    Unit_ApplyTrackThrottle(e);
    Entity_UpdateAnim(e);
    Entity_ApplyAimJoints(e);

    if (unit->meter_shown > 0) {
        Unit_UpdateGunPitch(e, ENTITY_EXT_F160(unit));
    }

    Unit_UpdateSteerWheels(e);
    Unit_AnimateTreads(e, step);
    Unit_SpinWheels(e);
    Entity_UpdateZones(e);
}
