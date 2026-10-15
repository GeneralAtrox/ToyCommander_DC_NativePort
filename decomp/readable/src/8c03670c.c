#include "game.h"

/* Per-frame update of a kind-6 unit. Nothing runs for an entity without a model or with a frozen deadline.
 * A timed unit clears its deadline once g_gameTime has reached it. */
void Entity_FrameKind6(Entity *e)
{
    RigidBody *body = e->body;
    UnitExt *unit = e->ext.unit;

    if (body->model == NULL) {
        return;
    }
    if (unit->kind6_deadline == 0xffffffffu) {
        return;
    }

    Entity_ClearHitRefs(e);
    Entity_UpdateAnim(e);
    Entity_ApplyAimJoints(e);
    Entity_UpdateLinks(e);
    Entity_UpdateTrack(e);
    Entity_StepGrid(e);
    Entity_UpdateAimJoints(e);

    if (unit->kind6_timed <= 0) {
        return;
    }
    if (g_gameTime < unit->kind6_deadline) {
        return;
    }
    unit->kind6_deadline = 0;
}
