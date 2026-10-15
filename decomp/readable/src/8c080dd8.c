#include "game.h"

/* Starts a walk over the MeshGroups of a mesh: the iterator records the mesh and its polygon count, and
 * returns the first group (NULL when the mesh has no polygons). */
MeshGroup *Lib_MeshPartIterBegin(LibMeshPartIter *iter, Mesh *mesh)
{
    if (iter == NULL) {
        return NULL;
    }

    iter->remaining = 0;
    iter->part = NULL;
    iter->mesh = mesh;

    if (mesh != NULL) {
        iter->remaining = (s32)mesh->total_polys;
        if (iter->remaining > 0) {
            iter->part = (MeshGroup *)((u8 *)mesh + mesh->group_offset);
        }
    }

    return iter->part;
}
