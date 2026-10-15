#include "game.h"

/* Frame update for a kind-11 unit: update the unit, refresh its grid position, then run the follow-up step. */
void Entity_FrameKind11(Entity *e, f32 step)
{
    Unit_UpdateKind11(e, 1, step);
    Entity_StepGrid(e);
    Unit_ControlK11(e, 1);
}
