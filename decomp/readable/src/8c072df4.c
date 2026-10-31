#include "game.h"

/* Callee types for the two mesh callbacks: four register arguments, then the eight stack words of the frame. */
typedef u32 (*MeshVertexFn)(u32 a0, u32 a1, u32 a2, u32 a3,
                            u32 s0, u32 s1, u32 s2, u32 s3,
                            u32 s4, u32 s5, u32 s6, u32 s7);
typedef void (*MeshColourFn)(u32 a0, u32 a1, u32 a2, u32 a3,
                             u32 s0, u32 s1, u32 s2, u32 s3,
                             u32 s4, u32 s5, u32 s6, u32 s7);

/* Calls the vertex function g_meshVertexFns[0] on three points. Its stack words are the frame: the scratch cursor,
 * the parity, the phase, and the vertex colour words (attr fields as they stand before the call, a zero word). */
static u32 call_vertex_fn(u32 parity, const ScreenPoint *first, const ScreenPoint *second, const ScreenPoint *third,
                          u8 *cursor, s32 phase, const PvrTexAttr *attr)
{
    MeshVertexFn fn;

    fn = (MeshVertexFn)(uintptr_t)g_meshVertexFns[0];
    return fn(parity, (u32)(uintptr_t)first, (u32)(uintptr_t)second, (u32)(uintptr_t)third,
              (u32)(uintptr_t)cursor, parity, (u32)phase,
              attr->offset_argb, attr->base_argb,
              *(const u32 *)&attr->u, *(const u32 *)&attr->v, 0u);
}

/* Calls the colour function g_meshColorFn: it writes the texture coordinates into attr->u and attr->v. */
static void call_colour_fn(PvrTexAttr *attr, u32 pos, const Vec3 *normal, u8 *cursor, u32 parity, s32 phase)
{
    MeshColourFn fn;

    fn = (MeshColourFn)(uintptr_t)g_meshColorFn;
    fn((u32)(uintptr_t)&attr->u, pos, (u32)(uintptr_t)normal, 0u,
       (u32)(uintptr_t)cursor, parity, (u32)phase,
       attr->offset_argb, attr->base_argb,
       *(const u32 *)&attr->u, *(const u32 *)&attr->v, 0u);
}

/* Marks the last vertex written to the TA buffer as the end of its strip. */
static void end_strip(void)
{
    *(u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
}

/* Writes a strip of textured vertices. param_1 points to records of two u16 (a screen point index, then a normal
 * index), 4 bytes apart; each step adds one triangle's new vertex. A failed vertex call ends the strip. */
void Mesh_WriteTexStrip(u32 recordAddr, s32 posBase, s32 vertexCount)
{
    const u16 *record;
    ScreenPoint *first;
    ScreenPoint *prev;
    ScreenPoint *last;
    u8 *cursor;
    u32 parity;
    s32 phase;
    u32 pos;
    s32 count;
    u32 res;
    PvrTexAttr attr;

    cursor = g_meshScratchBase + 4;
    parity = 1u;
    phase = 0;
    attr.offset_argb = 0u;
    record = (const u16 *)(uintptr_t)recordAddr;
    prev = &g_meshScreenPoints[record[0]];
    record += 2;
    last = &g_meshScreenPoints[record[0]];
    pos = (u32)posBase + 8u;
    count = vertexCount - 2;

    while (count > 0) {
        first = prev;
        prev = last;
        record += 2;
        cursor += 4;
        pos += 8u;
        parity ^= 1u;
        last = &g_meshScreenPoints[record[0]];
        phase >>= 1;
        res = call_vertex_fn(parity, first, prev, last, cursor, phase, &attr);
        if (res == 0u) {
            if (phase == 0) {
                call_colour_fn(&attr, pos - 16u, g_meshNormals + record[-3], cursor, parity, phase);
                attr.base_argb = *(const u32 *)(cursor - 8);
            }
            PvrVertex_WriteTexAttr((const TaVertexPos *)first, &attr);
            call_colour_fn(&attr, pos - 8u, g_meshNormals + record[-1], cursor, parity, phase);
            attr.base_argb = *(const u32 *)(cursor - 4);
            PvrVertex_WriteTexAttr((const TaVertexPos *)prev, &attr);
            phase = 2;

            for (;;) {
                call_colour_fn(&attr, pos, g_meshNormals + record[1], cursor, parity, phase);
                attr.base_argb = *(const u32 *)cursor;
                PvrVertex_WriteTexAttr((const TaVertexPos *)last, &attr);
                count -= 1;
                if (count == 0) {
                    break;
                }
                first = prev;
                prev = last;
                record += 2;
                cursor += 4;
                pos += 8u;
                parity ^= 1u;
                last = &g_meshScreenPoints[record[0]];
                res = call_vertex_fn(parity, first, prev, last, cursor, phase, &attr);
                if (res != 0u) {
                    break;
                }
            }
            end_strip();
        }
        count -= 1;
    }
    g_meshScratchBase = cursor + 4;
}
