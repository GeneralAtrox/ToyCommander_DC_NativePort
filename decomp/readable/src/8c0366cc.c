#include "game.h"

/* Frame function of a static entity (kind 5): it has no per-frame work, so it only clears the entity's hit references. */
void Entity_FrameKind5Static(Entity *e)
{
    Entity_ClearHitRefs(e);
}
