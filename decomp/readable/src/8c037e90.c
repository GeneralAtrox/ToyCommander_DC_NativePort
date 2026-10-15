#include "game.h"

/* Updates one mesh-list entity's grid node. Bit 0x1000000 of state_flags records that the update was done;
 * bit 0x800000 forces it. The event flags are cleared at the end. */
static void MeshEntity_Refresh(Entity *entity)
{
    if ((entity->state_flags & ENTITY_STATE_HALTED) != 0) {
        return;
    }

    if ((entity->state_flags & 0x800000u) == 0) {
        if ((entity->state_flags & 0x1000000u) == 0) {
            if (entity->event_flags == 0) {
                Entity_UpdateMesh(entity, ENTITY_GRID_PHASE_AFTER);
                entity->state_flags |= 0x1000000u;
            }
        } else if (entity->event_flags != 0) {
            entity->state_flags &= ~0x1000000u;
        }
    } else if ((entity->state_flags & 0x1000000u) == 0) {
        Entity_UpdateMesh(entity, ENTITY_GRID_PHASE_AFTER);
        entity->state_flags |= 0x1000000u;
    }

    entity->event_flags = 0;
}

/* Walks the mesh list of the current world and refreshes each entity in it. */
void World_RefreshMeshList(void)
{
    GameWorld *world;
    Entity *entity;
    EntityExtMesh *ext;

    world = g_world;
    if (WORLD_MESH_LIST_ON(world) == 0) {
        return;
    }

    entity = WORLD_MESH_LIST(world);
    while (entity != NULL) {
        ext = entity->ext.mesh;
        MeshEntity_Refresh(entity);
        entity = ext->next;
    }
}
