#include "game.h"

/* Per-frame update of a kind 12 unit: update it (clearing its hits), move its grid node, then run its controls. */
void Entity_FrameKind12(Entity *e, f32 step)
{
    Unit_UpdateKind12(e, 1, step);
    Entity_StepGrid(e);
    Unit_ControlK12(e, 1);
}
