#include "game.h"

/* Submits one vertex of the disc at (x, y), at depth 1e-5, with the given colour and PCW. */
static void write_disc_vertex(f32 x, f32 y, u32 argb, u32 pcw)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = 1e-5f;
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

/* Draws a flat disc around center as 36 ten-degree steps. Each step submits the centre, the previous and current
 * points of the radius_a ring (mid colour), then the previous and current points of the radius_b ring (rim colour). */
void Draw_Disc(const Vec2 *center, u32 center_argb, u32 mid_argb, u32 rim_argb, f32 radius_a, f32 radius_b)
{
    u32 angle = 0;
    s32 step;
    /* Ring points at angle 0. The 0.0f + y keeps the sign of a zero centre y as the original does. */
    f32 prev_a_x = radius_a + center->x;
    f32 prev_a_y = 0.0f + center->y;
    f32 prev_b_x = radius_b + center->x;
    f32 prev_b_y = 0.0f + center->y;

    for (step = 0; step < 36; step++) {
        f32 sin_v;
        f32 cos_v;
        f32 cur_a_x;
        f32 cur_a_y;
        f32 cur_b_x;
        f32 cur_b_y;

        /* fsca angles: 0x10000 per turn, 0x71c per step. */
        angle += 0x71c;
        sh4_fsca(angle, &sin_v, &cos_v);

        cur_a_x = cos_v * radius_a + center->x;
        cur_a_y = sin_v * radius_a + center->y;
        cur_b_x = cos_v * radius_b + center->x;
        cur_b_y = sin_v * radius_b + center->y;

        write_disc_vertex(center->x, center->y, center_argb, 0xe0000000u);
        write_disc_vertex(prev_a_x, prev_a_y, mid_argb, 0xe0000000u);
        write_disc_vertex(cur_a_x, cur_a_y, mid_argb, 0xe0000000u);
        write_disc_vertex(prev_b_x, prev_b_y, rim_argb, 0xe0000000u);
        write_disc_vertex(cur_b_x, cur_b_y, rim_argb, 0xf0000000u);

        prev_a_x = cur_a_x;
        prev_a_y = cur_a_y;
        prev_b_x = cur_b_x;
        prev_b_y = cur_b_y;
    }
}
