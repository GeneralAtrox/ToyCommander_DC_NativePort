#include "game.h"

/* Calls the mesh vertex callback (g_meshVertexFns[0]) with the side flag and three points. */
static u32 call_vertex_fn(u32 side, const ScreenPoint *a, const ScreenPoint *b, const ScreenPoint *c)
{
    u32 (*vertex_fn)(u32, u32, u32, u32);

    vertex_fn = (u32 (*)(u32, u32, u32, u32))(uintptr_t)g_meshVertexFns[0];
    return vertex_fn(side, (u32)(uintptr_t)a, (u32)(uintptr_t)b, (u32)(uintptr_t)c);
}

/* Draws one line vertex at point with the colour word color. */
static void draw_line_vertex(const ScreenPoint *point, u32 color)
{
    sh4_set_r(14, sh4_r(14));
    Draw_PutLineVertex(point, color);
}

/* Marks the last TA vertex written as the end of its strip. */
static void end_strip(void)
{
    u32 *last_vertex = (u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE);

    *last_vertex = PVR_PCW_VERTEX_END;
}

/* Draws the edges of a point strip. Each step takes the next index of the list, runs the vertex callback on the
 * last three points, and when it accepts them draws the points with colour words from g_meshScratchBase. */
void Mesh_DrawStripEdges(void *indices, s32 indexCount, u32 unusedR5)
{
    u32 param_1 = (u32)(uintptr_t)indices;
    u32 param_r5 = indexCount;
    s32 param_2 = unusedR5;
    const u16 *entry = (const u16 *)(uintptr_t)param_1;
    ScreenPoint *points = g_meshScreenPoints;
    u32 *color_cursor = (u32 *)(g_meshScratchBase + 4);
    ScreenPoint *cur = points + entry[0];
    ScreenPoint *ahead;
    u32 side = 1;
    u32 recent_emit = 0;
    u32 color = 0;
    s32 remaining = (s32)((u32)param_2 - 2u);

    (void)param_r5;

    /* List entries are 4 bytes apart. */
    entry += 2;
    ahead = points + entry[0];

    while (remaining > 0) {
        ScreenPoint *prev;
        u32 res;

        entry += 2;
        color_cursor += 1;
        prev = cur;
        cur = ahead;
        ahead = points + entry[0];
        side ^= 1;
        /* Non-zero only when the previous step emitted. */
        recent_emit >>= 1;

        res = call_vertex_fn(side, prev, cur, ahead);
        if (res == 0) {
            if (recent_emit == 0) {
                color = color_cursor[-2];
            }
            draw_line_vertex(prev, color);
            color = color_cursor[-1];
            draw_line_vertex(cur, color);
            recent_emit = 2;

            for (;;) {
                color = color_cursor[0];
                draw_line_vertex(ahead, color);
                remaining -= 1;
                if (remaining == 0) {
                    break;
                }

                entry += 2;
                color_cursor += 1;
                prev = cur;
                side ^= 1;
                cur = ahead;
                ahead = points + entry[0];
                res = call_vertex_fn(side, prev, cur, ahead);
                if (res != 0) {
                    break;
                }
            }
            end_strip();
        }
        remaining -= 1;
    }

    g_meshScratchBase = (u8 *)(color_cursor + 1);
}
