#include "game.h"

/* Per-frame update of a kind 9 entity. Nothing is done unless the entity is running. */
void Entity_FrameKind9(Entity *e, f32 step)
{
    if (Entity_IsRunning(e) == 0) {
        return;
    }
    Entity_ClearHitRefs(e);
    Entity_UpdateLinks(e);
    Entity_UpdateTrack(e);
    Unit_ApplyTrackThrottle(e);
    Entity_UpdateAnim(e);
    Entity_ApplyAimJoints(e);
    Unit_AnimateTreads(e, step);
    Unit_SpinWheels(e);
    Entity_UpdateZones(e);
    Entity_StepGrid(e);
    Entity_UpdateAimJoints(e);
    Unit_UpdateContacts((Entity *)(uintptr_t)((s32)(uintptr_t)e));
    Entity_ExpireHit((Entity *)e);
}
