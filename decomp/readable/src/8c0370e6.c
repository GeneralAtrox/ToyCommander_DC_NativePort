#include "game.h"

/* Steps the bodies of the list B entities (kinds 10 to 12) and updates their unit state and grid nodes. */
void Units_UpdateTrackBodies(f32 step)
{
    GameWorld *world = g_world;
    Entity *entity;
    EntityExtB *ext;
    RigidBody *body;

    if (world->list_b_count == 0) {
        return;
    }

    /* Physics step for the disabled-flag bodies that are active and not halted. */
    entity = world->list_b;
    while (entity != NULL) {
        ext = entity->ext.b;
        if ((entity->state_flags & ENTITY_STATE_HALTED) == 0 &&
            (entity->state_flags & ENTITY_STATE_ACTIVE) != 0) {
            body = entity->body;
            if ((body->flags & RIGID_DISABLED) != 0) {
                body->flags &= ~RIGID_ASLEEP;
                if (entity->desc->kind == 10) {
                    sh4_set_r(14, sh4_r(14));
                    Physics_StepEntityKind10(entity);
                } else if (entity->desc->kind == 11 || entity->desc->kind == 12) {
                    Physics_StepEntityKind11(entity);
                }
            }
        }
        entity = ext->next;
    }

    /* Unit update for every list B entity that is not halted. */
    world = g_world;
    entity = world->list_b;
    while (entity != NULL) {
        if ((entity->state_flags & ENTITY_STATE_HALTED) == 0) {
            body = entity->body;
            if ((body->flags & RIGID_DISABLED) != 0) {
                if (entity->desc->kind == 10) {
                    sh4_set_r(14, sh4_r(14));
                    Unit_UpdateKind10(entity, 1, step);
                } else if (entity->desc->kind == 11) {
                    sh4_set_r(14, sh4_r(14));
                    Unit_UpdateKind11(entity, 1, step);
                } else if (entity->desc->kind == 12) {
                    sh4_set_r(14, sh4_r(14));
                    Unit_UpdateKind12(entity, 1, step);
                }
            }
        }
        entity = entity->ext.b->next;
    }

    /* Per-entity grid update, unless the entity has ENTITY_STATE_NO_GRID. */
    world = g_world;
    entity = world->list_b;
    while (entity != NULL) {
        if ((entity->state_flags & ENTITY_STATE_HALTED) == 0) {
            body = entity->body;
            if ((body->flags & RIGID_DISABLED) != 0) {
                Entity_UpdateMesh((Entity *)(uintptr_t)((s32)(uintptr_t)entity), 1);
                if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0) {
                    sh4_set_r(14, sh4_r(14));
                    GridNode_Update(&entity->grid);
                }
            }
        }
        entity = entity->ext.b->next;
    }
}
