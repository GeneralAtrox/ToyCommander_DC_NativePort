#include "game.h"

/* Queues an animation on an entity. The queued id is stored and the animation is started only when it changes. */
void Entity_QueueAnim(Entity *e, s32 anim_id)
{
    EntityExtBase *ext = e->ext.base;

    if (ENTITY_EXT_ANIM_QUEUED(ext) == anim_id) {
        return;
    }
    ENTITY_EXT_ANIM_QUEUED(ext) = anim_id;
    Entity_StartAnim(e, anim_id);
}
