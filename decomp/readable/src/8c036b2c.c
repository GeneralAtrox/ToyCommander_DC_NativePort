#include "game.h"

/* Per-frame update of a kind-10 entity: the unit step, then the grid step, then Unit_ControlK10. */
void Entity_FrameKind10(Entity *e, f32 step)
{
    Unit_UpdateKind10(e, 1, step);
    Entity_StepGrid(e);
    Unit_ControlK10(e, 1);
}
