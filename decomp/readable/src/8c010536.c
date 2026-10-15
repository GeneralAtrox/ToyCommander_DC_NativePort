#include "game.h"

/* Starts an entity's animation controller: a new LibAnimCtrl plays its current animation from the current time.
 * Entities that are not animated only drop the body's control pointer. */
void Entity_InitAnimCtrl(Entity *e)
{
    RigidBody *body = e->body;
    EntityExtBase *ext = e->ext.base;
    LibAnimCtrl *ctrl;
    void *anim = NULL;

    ENTITY_EXT_ANIM_RESULT(ext) = 0;
    if (ENTITY_EXT_ANIMATED(ext) == 0) {
        body->control = NULL;
        return;
    }

    e->state_flags |= ENTITY_STATE_POSE_ANIM;
    ctrl = World_Alloc(LIB_ANIM_CTRL_SIZE);
    if (ENTITY_EXT_ANIM_CURRENT(ext) > 0) {
        anim = World_GetAnim(ENTITY_EXT_ANIM_CURRENT(ext));
    }
    ENTITY_EXT_ANIM_QUEUED(ext) = 0;
    Anim_Start((MeshNode *)body, ctrl, anim, g_gameTime);
}
