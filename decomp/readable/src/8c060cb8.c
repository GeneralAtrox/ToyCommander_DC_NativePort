#include "game.h"

/* Starts an iterator at the first group of a mesh; polys_left is the mesh's total polygon count. */
void MeshIter_Init(MeshIter *it, const Mesh *mesh)
{
    MeshGroup *first_group;
    u32 total_polys;

    first_group = (MeshGroup *)((const u8 *)mesh + mesh->group_offset);
    total_polys = mesh->total_polys;
    it->group = first_group;
    it->polys_left = (s32)total_polys;
}
