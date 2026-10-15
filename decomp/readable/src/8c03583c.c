#include "game.h"

/* While the entity's state flag 0x20 is set, the body's RIGID_DISABLED bit follows the motion's
 * ENTITY_MOTION_FLAG_4 bit. */
void Entity_SyncTrackBodyFlag(Entity *e)
{
    RigidBody *body;

    if ((e->state_flags & ENTITY_STATE_MOTION_BODY) == 0u) {
        return;
    }

    body = e->body;
    if ((e->motion.flags & ENTITY_MOTION_FLAG_4) != 0u) {
        body->flags |= RIGID_DISABLED;
    } else {
        body->flags &= ~RIGID_DISABLED;
    }
}
