#include "game.h"

/* Relinks the entity, then advances its track; the track's result is not used. */
void Entity_FrameKind4(Entity *e)
{
    Entity_UpdateLinks(e);
    (void)Entity_UpdateTrack(e);
}
