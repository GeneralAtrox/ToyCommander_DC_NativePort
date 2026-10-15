#include "game.h"

/* Per-frame update of a kind 7 entity: while it is running, refresh its state, links, track and grid position. */
void Entity_FrameKind7(Entity *e)
{
    if (Entity_IsRunning(e) == 0) {
        return;
    }

    Entity_ClearHitRefs(e);
    Entity_UpdateAnim(e);
    Entity_ApplyAimJoints(e);
    Entity_UpdateLinks(e);
    Entity_UpdateTrack(e);
    Unit_ApplyTrackThrottle(e);
    Entity_UpdateZones(e);
    Entity_StepGrid(e);
    Entity_UpdateAimJoints(e);
    Entity_ExpireHit(e);
}
