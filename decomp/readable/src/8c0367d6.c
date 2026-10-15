#include "game.h"

/* Kind 8 entities run the same per-frame update as kind 7. */
void Entity_FrameKind8(Entity *e)
{
    Entity_FrameKind7(e);
}
