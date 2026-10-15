#include "game.h"

/* Gives entity param_1 the mesh with id param_2 and refreshes its grid node, unless the node is off. */
void Entity_SetMesh(s32 entity_id, s32 mesh_id)
{
    GameWorld *world;
    Entity *entity;
    EntityExtBase *ext;
    RigidBody *body;
    Mesh *mesh;

    if (mesh_id == 0) {
        return;
    }
    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_FLAGS) {
        return;
    }

    ext = entity->ext.base;
    if (ENTITY_EXT_GRID_ON(ext) == mesh_id) {
        return;
    }
    ENTITY_EXT_GRID_ON(ext) = mesh_id;

    body = entity->body;
    mesh = World_GetMesh(mesh_id);
    ((MeshNode *)body)->mesh = mesh;

    entity->event_flags |= ENTITY_EVENT_XFORM_SET;
    /* Bit 0x800000 set: clear bit 0x1000000. */
    if ((entity->state_flags & 0x00800000u) != 0u) {
        entity->state_flags &= ~0x01000000u;
    }
    if ((entity->state_flags & ENTITY_STATE_NO_GRID) != 0u) {
        return;
    }

    (void)GridNode_Refresh(&entity->grid);
}
