#include "game.h"

/* Calls the mesh vertex function for triangle a, b, c. A nonzero result rejects the triangle. */
static u32 call_mesh_vertex_fn(u32 winding, const ScreenPoint *a, const ScreenPoint *b, const ScreenPoint *c)
{
    u32 fn = g_meshVertexFns[0];

    return ((u32 (*)(u32, u32, u32, u32))(uintptr_t)fn)(winding, (u32)(uintptr_t)a, (u32)(uintptr_t)b, (u32)(uintptr_t)c);
}

/* Runs the mesh colour function: it stores the texture coordinates at attr->u and attr->v. */
static void call_mesh_colour_fn(PvrTexAttr *attr, u32 colour_in, u32 normal_index)
{
    u32 fn = g_meshColorFn;
    u32 normal = (u32)(uintptr_t)(g_meshNormals + normal_index);

    ((void (*)(u32, u32, u32))(uintptr_t)fn)((u32)(uintptr_t)&attr->u, colour_in, normal);
}

/* Colours one vertex from its two scratch words and writes it to the TA. */
static void write_strip_vertex(PvrTexAttr *attr, const ScreenPoint *vertex, u32 colour_in, u32 normal_index,
                               const u32 *colour_words)
{
    call_mesh_colour_fn(attr, colour_in, normal_index);
    attr->offset_argb = colour_words[0];
    attr->base_argb = colour_words[1];
    PvrVertex_WriteTexAttr((const TaVertexPos *)vertex, attr);
}

/* The last vertex written is the end of the strip. */
static void end_strip(u32 ta_cursor)
{
    *(u32 *)(uintptr_t)(ta_cursor - PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
}

/* Emits a triangle strip from the vertex stream. Each 4-byte record is a vertex index and a normal index. The
 * triangle window (a, b, c) slides one record at a time, and a rejected triangle ends the current strip. */
void fn_8c072c24(u32 param_1, s32 param_2, s32 param_3)
{
    u32 ta_cursor = sh4_r(14);
    const u16 *record = (const u16 *)(uintptr_t)param_1;
    u32 remaining;
    u32 winding = 1u;
    u32 colour_src = (u32)param_2 + 8u;
    u32 *colour_slot = (u32 *)g_meshScratchBase + 2;
    u32 in_strip = 0u;
    u32 a_colour_loaded = 0u;
    PvrTexAttr attr = {0};
    ScreenPoint *vertex_a;
    ScreenPoint *vertex_b;
    ScreenPoint *vertex_c;

    vertex_b = g_meshScreenPoints + record[0];
    record += 2;
    vertex_c = g_meshScreenPoints + record[0];
    remaining = (u32)param_3 - 2u;

    while ((s32)remaining > 0) {
        record += 2;
        colour_slot += 2;
        colour_src += 8u;
        winding ^= 1u;
        vertex_a = vertex_b;
        vertex_b = vertex_c;
        vertex_c = g_meshScreenPoints + record[0];

        if (call_mesh_vertex_fn(winding, vertex_a, vertex_b, vertex_c) != 0u) {
            if (in_strip != 0u) {
                end_strip(ta_cursor);
            }
            a_colour_loaded = in_strip;
            in_strip = 0u;
            remaining -= 1u;
            continue;
        }

        if (in_strip == 0u) {
            if (a_colour_loaded != 0u) {
                PvrVertex_WriteTexAttr((const TaVertexPos *)vertex_a, &attr);
            } else {
                write_strip_vertex(&attr, vertex_a, colour_src - 0x10u, (record - 4)[1], colour_slot - 4);
            }
            write_strip_vertex(&attr, vertex_b, colour_src - 8u, (record - 2)[1], colour_slot - 2);
        }
        write_strip_vertex(&attr, vertex_c, colour_src, record[1], colour_slot);
        remaining -= 1u;
        if (remaining == 0u) {
            end_strip(ta_cursor);
        }
        in_strip = 1u;
    }

    g_meshScratchBase = (u8 *)colour_slot + 8;
}
