#include "game.h"

/* Steps the active entities on list B. A body that is not disabled is woken before its entity is
 * stepped by kind. The next entity is read from ext.b, which is read before the step. */
void Physics_UpdateListB(void)
{
    GameWorld *world = g_world;
    Entity *entity;
    EntityExtB *ext;
    RigidBody *body;
    const EntityDesc *desc;
    u32 state;

    if (world->list_b_count == 0) {
        return;
    }
    entity = world->list_b;
    while (entity != NULL) {
        ext = entity->ext.b;
        state = entity->state_flags;
        if ((state & ENTITY_STATE_HALTED) == 0 && (state & ENTITY_STATE_ACTIVE) != 0) {
            body = entity->body;
            if ((body->flags & RIGID_DISABLED) == 0) {
                body->flags &= ~RIGID_ASLEEP;
                desc = entity->desc;
                if (desc->kind == 10) {
                    Physics_StepEntityKind10(entity);
                } else if (desc->kind == 11 || desc->kind == 12) {
                    Physics_StepEntityKind11(entity);
                }
            }
        }
        entity = ext->next;
    }
}
