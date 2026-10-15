#include "game.h"

/* Steps past count polygons of any size, starting at poly. Each polygon is a u16 vertex count, 2 bytes of
 * padding (4 bytes in all) and vertSize bytes per vertex. */
static u8 *SkipPolygons(u8 *poly, u16 count, u32 vertSize)
{
    u16 vertCount;

    while (count > 0) {
        vertCount = *(u16 *)poly;
        poly += 4 + vertSize * vertCount;
        count--;
    }
    return poly;
}

/* Advances the iterator past the current group and returns the next one, or NULL when no polygons are left.
 * The group's polygon count is subtracted from iter->remaining first. */
MeshGroup *Lib_MeshPartIterNext(LibMeshPartIter *iter)
{
    MeshGroup *group = iter->part;
    u8 *polyData;

    iter->remaining -= group->tri_count;
    iter->remaining -= group->quad_count;
    iter->remaining -= group->poly_count;
    if (iter->remaining <= 0) {
        iter->part = NULL;
        return NULL;
    }

    /* The polygon data follows the 0x14-byte group header. */
    polyData = (u8 *)group + 0x14;
    if ((group->flags & MESH_GROUP_UV) != 0) {
        polyData += LIB_MESH_TRI_SIZE_UV * group->tri_count;
        polyData += LIB_MESH_QUAD_SIZE_UV * group->quad_count;
        polyData = SkipPolygons(polyData, group->poly_count, LIB_MESH_VERT_SIZE_UV);
    } else {
        polyData += LIB_MESH_TRI_SIZE * group->tri_count;
        polyData += LIB_MESH_QUAD_SIZE * group->quad_count;
        polyData = SkipPolygons(polyData, group->poly_count, LIB_MESH_VERT_SIZE);
    }

    iter->part = (MeshGroup *)polyData;
    return (MeshGroup *)polyData;
}
