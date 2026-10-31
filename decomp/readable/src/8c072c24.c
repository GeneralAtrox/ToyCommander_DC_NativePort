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

/* Marks the last vertex written to the TA as the end of its strip. */
static void end_strip(void)
{
    *(u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
}

/* Emits a triangle strip from the vertex stream. Each 4-byte record is a vertex index and a normal index. The
 * triangle window (a, b, c) slides one record at a time. A rejected triangle ends the strip; a strip that is
 * restarted after a rejection writes all three of its first vertices, a continued one only its new vertex. */
void Mesh_EmitStrip4(u32 recordStream, s32 colourStream, s32 count)
{
    const u16 *record = (const u16 *)(uintptr_t)recordStream;
    u32 *colour_slot = (u32 *)g_meshScratchBase + 2;
    u32 colour_src = (u32)colourStream + 8u;
    s32 remaining = count - 2;
    u32 winding = 1u;
    u32 continued = 0u;
    u32 attr_is_current = 0u;
    PvrTexAttr attr;
    ScreenPoint *vertex_a;
    ScreenPoint *vertex_b;
    ScreenPoint *vertex_c;

    vertex_b = g_meshScreenPoints + record[0];
    record += 2;
    vertex_c = g_meshScreenPoints + record[0];

    while (remaining > 0) {
        record += 2;
        colour_slot += 2;
        colour_src += 8u;
        winding ^= 1u;
        vertex_a = vertex_b;
        vertex_b = vertex_c;
        vertex_c = g_meshScreenPoints + record[0];
        remaining -= 1;

        if (call_mesh_vertex_fn(winding, vertex_a, vertex_b, vertex_c) != 0u) {
            if (continued) {
                end_strip();
            } else {
                attr_is_current = 0u;
            }
            continued = 0u;
            continue;
        }

        if (!continued) {
            if (attr_is_current) {
                PvrVertex_WriteTexAttr((const TaVertexPos *)vertex_a, &attr);
            } else {
                write_strip_vertex(&attr, vertex_a, colour_src - 0x10u, (record - 4)[1], colour_slot - 4);
            }
            write_strip_vertex(&attr, vertex_b, colour_src - 8u, (record - 2)[1], colour_slot - 2);
            attr_is_current = 1u;
        }
        write_strip_vertex(&attr, vertex_c, colour_src, record[1], colour_slot);
        if (remaining == 0) {
            end_strip();
        }
        continued = 1u;
    }

    g_meshScratchBase = (u8 *)colour_slot + 8;
}
