#include "game.h"

/* Gives one entity of the mesh list its three scratch areas, carved from the heap at cursor. Each area is as large
 * as the biggest of its meshes needs (NULL when that is 0). Then the entity's own mesh node is updated in the grid.
 * Returns the heap cursor after the areas. */
static u8 *MeshList_AllocEntityScratch(Entity *entity, MeshNode *scratch_node, u8 *cursor)
{
    EntityExtMesh *ext = entity->ext.mesh;
    MeshNode *entity_node = (MeshNode *)entity->body;
    s32 scratch_a_size = 0;
    s32 shapes_size = 0;
    s32 scratch_size = 0;
    s32 *mesh_slot;

    for (mesh_slot = ext->mesh_ids; mesh_slot < ext->mesh_ids + 5; mesh_slot++) {
        s32 mesh_id = *mesh_slot;
        s32 size;

        if (mesh_id > 0) {
            scratch_node->mesh = World_GetMesh(mesh_id);

            size = MeshNode_GetScratchSizeA(scratch_node);
            if (size > scratch_a_size) {
                scratch_a_size = size;
            }

            size = MeshNode_GetShapesSize(scratch_node);
            if (size > shapes_size) {
                shapes_size = size;
            }

            size = MeshNode_GetScratchSize(scratch_node);
            if (size > scratch_size) {
                scratch_size = size;
            }
        }
    }

    if (scratch_a_size > 0) {
        entity->scratch_a = cursor;
        cursor += scratch_a_size;
    } else {
        entity->scratch_a = NULL;
    }

    if (shapes_size > 0) {
        entity->scratch_shapes = cursor;
        cursor += shapes_size;
    } else {
        entity->scratch_shapes = NULL;
    }

    if (scratch_size > 0) {
        entity->scratch_mesh = cursor;
        cursor += scratch_size;
    } else {
        entity->scratch_mesh = NULL;
    }

    if (entity_node->mesh != NULL) {
        Entity_UpdateGrid(entity);
    }

    return cursor;
}

/* Gives every entity on the mesh list its scratch areas, taken from the heap end and moving it past them. The
 * view transform is set to unit scale with no offset while the size queries run, then restored. */
void World_AllocMeshScratch(void)
{
    GameWorld *world = g_world;
    WorldMemory *mem = &world->mem;
    Transform saved_view;
    MeshNode scratch_node = {0};
    Entity *entity;
    u8 *cursor;

    if (world->mesh_list_on == 0u) {
        return;
    }

    saved_view = g_viewTransform;
    Mat3_SetScale(&g_viewTransform.rot, 1.0f);
    g_viewTransform.pos.x = 0.0f;
    g_viewTransform.pos.y = 0.0f;
    g_viewTransform.pos.z = 0.0f;

    cursor = mem->heap_cur;
    entity = world->mesh_list;
    while (entity != NULL) {
        cursor = MeshList_AllocEntityScratch(entity, &scratch_node, cursor);
        entity = entity->ext.mesh->next;
    }

    mem->heap_cur = cursor;
    mem->heap_mark = cursor;
    g_viewTransform = saved_view;
}
