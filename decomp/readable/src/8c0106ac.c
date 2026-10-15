#include "game.h"

/* Makes anim_id the entity's current animation. Nothing happens when it already is; otherwise the animation
 * is started now, unless another one is queued to start when the current one ends. */
void Entity_SetAnim(Entity *e, s32 anim_id)
{
    EntityExtBase *ext = e->ext.base;

    if (anim_id == ext->anim_current) {
        return;
    }
    ext->anim_current = anim_id;
    if (ENTITY_EXT_ANIM_QUEUED(ext) != 0) {
        return;
    }
    Entity_StartAnim(e, anim_id);
}
