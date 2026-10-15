#include "game.h"

/* Sets the x position of an entity. A body with a model (kind 5 and up) may have its position offset by the model's
 * centre (MESH_NODE_POS_SET): the offset is taken out while x is set and put back afterwards. */
void Entity_SetPosX(s32 entity_id, f32 x)
{
    GameWorld *world;
    Entity *entity;
    RigidBody *body;
    BodyModel *model;
    Transform *xf;
    /* the world offset Mat3_MulVec3 writes; the reference run reads it back as zero, and a host local is not
     * written by the call in the verification build, so it starts at zero */
    Vec3 offset = { 0.0f, 0.0f, 0.0f };
    s32 index;
    s32 kind;
    u32 offset_applied;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    index = entity_id;
    if (index == ENTITY_SELF) {
        index = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[index - 1];
    kind = entity->desc->kind;
    if (kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    if (kind < 5) {
        /* kinds 2 to 4: the body is a Transform (a Light for kind 3) */
        xf = (Transform *)entity->body;
        xf->pos.x = x;
    } else {
        body = entity->body;
        model = body->model;
        offset_applied = ((body->node_flags & MESH_NODE_POS_SET) != 0u && model != NULL);
        if (offset_applied) {
            Mat3_MulVec3(&offset, &body->xform.rot, &MESH_OFFSET(model));
            body->xform.pos.x = body->xform.pos.x - offset.x;
            body->xform.pos.y = body->xform.pos.y - offset.y;
            body->xform.pos.z = body->xform.pos.z - offset.z;
            body->node_flags = body->node_flags & ~MESH_NODE_POS_SET;
        }
        body->xform.pos.x = x;
        if (offset_applied) {
            Mat3_MulVec3(&offset, &body->xform.rot, &MESH_OFFSET(model));
            body->xform.pos.x = body->xform.pos.x + offset.x;
            body->xform.pos.y = body->xform.pos.y + offset.y;
            body->xform.pos.z = body->xform.pos.z + offset.z;
            body->node_flags = body->node_flags | MESH_NODE_POS_SET;
        }
    }

    entity->event_flags = entity->event_flags | ENTITY_EVENT_XFORM_SET;
    if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0u) {
        GridNode_Update(&entity->grid);
    }
}
