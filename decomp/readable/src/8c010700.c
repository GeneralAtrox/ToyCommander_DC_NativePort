#include "game.h"

/* Advances the animation of the entity's body by time. Animation events raised while it runs are sent to
 * Entity_OnAnimEvent for this entity; the handler is cleared again afterwards. */
u32 Entity_AdvanceAnim(Entity *e, u32 time)
{
    MeshNode *body;
    u32 result;

    body = (MeshNode *)e->body;
    g_animEventEntity = e;
    g_animEventHandler = Entity_OnAnimEvent;
    result = Anim_Advance(body, time);
    g_animEventHandler = 0;
    return result;
}
