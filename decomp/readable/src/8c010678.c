#include "game.h"

/* Starts animation anim_id on the entity's body at the current game time. anim_id <= 0 means no animation. */
void Entity_StartAnim(Entity *e, s32 anim_id)
{
    void *anim = NULL;

    if (anim_id > 0) {
        anim = World_GetAnim(anim_id);
    }
    Anim_Change((MeshNode *)e->body, anim, g_gameTime);
}
