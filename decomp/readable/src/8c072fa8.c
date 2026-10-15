#include "game.h"

/* The screen point that a mesh vertex's position index refers to. */
static ScreenPoint *screen_point_for(const MeshVertRef *vert)
{
    return &g_meshScreenPoints[vert->pos];
}

/* Emits a triangle strip: the first three vertices make a triangle, and each following vertex makes one more
 * triangle with the two before it. */
void Lib_ModVolEmitPoly(const MeshVertRef *verts, const f32 *uvs, s32 count)
{
    const MeshVertRef *vert;
    ScreenPoint *first;
    ScreenPoint *second;
    ScreenPoint *third;
    u32 triangle_count;

    (void)uvs;
    sh4_set_r(14, sh4_r(14));

    triangle_count = (u32)count - 2u;
    first = screen_point_for(&verts[0]);
    second = screen_point_for(&verts[1]);
    third = screen_point_for(&verts[2]);
    vert = &verts[2];

    for (;;) {
        Pvr_EmitModifierTriangle((const TaVertexPos *)first,
                                 (const TaVertexPos *)second,
                                 (const TaVertexPos *)third);

        triangle_count = triangle_count - 1u;
        if (triangle_count == 0u) {
            break;
        }

        first = second;
        second = third;
        vert++;
        third = screen_point_for(vert);
    }
}
