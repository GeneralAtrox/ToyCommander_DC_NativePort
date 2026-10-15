#include "game.h"

/* Finds the nearest sleeping body on list A within range of entity id that is inside its view cone, and
 * returns that body's entity id (ENTITY_NONE if there is none). Distances are compared squared. */
s32 Entity_FindNearestInCone(s32 id, f32 range, s32 cone_angle)
{
    GameWorld *world;
    Entity *self;
    RigidBody *self_body;
    Entity *entity;
    EntityExtA *ext;
    RigidBody *body;
    Vec3 offset;
    f32 nearest_sq;
    f32 dist_sq;
    s32 found_id = ENTITY_NONE;

    if (id == ENTITY_NONE) {
        return ENTITY_NONE;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    self = world->entities[id - 1];
    if (self->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return ENTITY_NONE;
    }

    nearest_sq = range * range;
    self_body = self->body;
    entity = world->list_a;
    while (entity != NULL) {
        ext = entity->ext.a;
        if ((entity->state_flags & (ENTITY_STATE_HALTED | ENTITY_STATE_HALTED_A)) == 0) {
            body = entity->body;
            if ((body->flags & RIGID_ASLEEP) != 0 && (body->flags & (RIGID_HELD | RIGID_DISABLED)) == 0) {
                ScriptVec3_Sub(&offset, &self_body->xform.pos, &body->xform.pos);
                dist_sq = Vec3_LengthSq(&offset);
                if (nearest_sq > dist_sq) {
                    if (Transform_InViewCone(&self_body->xform, &body->xform.pos, cone_angle) != 0) {
                        nearest_sq = dist_sq;
                        found_id = entity->value_84;
                    }
                }
            }
        }
        entity = ext->next;
    }

    return found_id;
}
