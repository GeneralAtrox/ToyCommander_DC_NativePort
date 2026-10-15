#include "game.h"

/* Makes carrier_id the carrier of entity id (kinds 7 and 8), so the entity moves with it. carrier_id 0 clears the
 * carrier. A kind 10 carrier taking the entity from a kind 11 or 12 carrier also resets its joint pose 1. */
void Entity_SetCarrier(s32 id, s32 carrier_id)
{
    GameWorld *world;
    Entity *entity;
    Entity *carrier;
    Entity *old_carrier;
    JointPose *poses;
    s32 kind;
    s32 carrier_kind;
    s32 old_kind;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    kind = entity->desc->kind;
    if (kind < CARRY_KIND_MIN || kind > CARRY_KIND_MAX) {
        return;
    }

    if (carrier_id == ENTITY_NONE) {
        if ((entity->state_flags & ENTITY_STATE_CARRIED) == 0u) {
            return;
        }
        entity->carrier = NULL;
        entity->carrier_body = NULL;
        entity->state_flags &= ~ENTITY_STATE_CARRIED;
        return;
    }

    carrier = world->entities[carrier_id - 1];
    carrier_kind = carrier->desc->kind;
    if (carrier_kind < CARRIER_KIND_MIN) {
        return;
    }

    old_carrier = entity->carrier;
    if ((entity->state_flags & ENTITY_STATE_CARRIED) != 0u && old_carrier != NULL) {
        old_kind = old_carrier->desc->kind;
        if ((old_kind == ENTITY_KIND_UNIT_K11 || old_kind == ENTITY_KIND_UNIT_K12)
            && carrier_kind == ENTITY_KIND_UNIT_K10) {
            poses = Entity_GetJointPoses(entity);
            if (poses != NULL) {
                Mem_Zero(poses + 1, (u32)sizeof(JointPose));
                poses[1].scale = 1.0f;
            }
        }
    }

    entity->carrier = carrier;
    entity->carrier_body = carrier->body;
    entity->state_flags |= ENTITY_STATE_CARRIED;
}
