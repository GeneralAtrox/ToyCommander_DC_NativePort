#include "game.h"

/* Calls fn for each triangle, quad and polygon of the current mesh group, moves the iterator past the group and
 * returns the number of polygons left in the mesh. */
s32 MeshIter_NextGroup(MeshIter *it, MeshPolyFn fn)
{
    MeshGroup *group = it->group;
    u8 *cursor = (u8 *)group + 0x14; /* the polygon data follows the group header */
    s32 count;
    u32 n;
    u8 *uvs;
    u32 polys;

    if ((group->flags & MESH_GROUP_UV) != 0) {
        /* A triangle is 3 vertex refs and 3 UV pairs, a quad 4 and 4. */
        for (count = group->tri_count; count > 0; count--) {
            fn((const MeshVertRef *)cursor, (const f32 *)(cursor + 0x0c), 3);
            cursor += 0x24;
        }
        for (count = group->quad_count; count > 0; count--) {
            fn((const MeshVertRef *)cursor, (const f32 *)(cursor + 0x10), 4);
            cursor += 0x30;
        }
        /* A polygon is a u16 count, 2 bytes of padding, the vertex refs, then one UV pair per vertex. */
        for (count = group->poly_count; count > 0; count--) {
            n = *(const u16 *)cursor;
            uvs = cursor + 4 + 4 * n;
            fn((const MeshVertRef *)(cursor + 4), (const f32 *)uvs, (s32)n);
            cursor = uvs + 8 * n;
        }
    } else {
        for (count = group->tri_count; count > 0; count--) {
            fn((const MeshVertRef *)cursor, NULL, 3);
            cursor += 0x0c;
        }
        for (count = group->quad_count; count > 0; count--) {
            fn((const MeshVertRef *)cursor, NULL, 4);
            cursor += 0x10;
        }
        for (count = group->poly_count; count > 0; count--) {
            n = *(const u16 *)cursor;
            fn((const MeshVertRef *)(cursor + 4), NULL, (s32)n);
            cursor += 4 + 4 * n;
        }
    }

    polys = group->tri_count + group->quad_count + group->poly_count;
    it->polys_left = (s32)((u32)it->polys_left - polys);
    it->group = (MeshGroup *)cursor;
    return it->polys_left;
}
