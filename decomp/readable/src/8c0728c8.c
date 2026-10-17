#include "game.h"

/* One strip vertex: its position index and its normal index. */
typedef struct StripVert {
    u16 vertex;
    u16 normal;
} StripVert;

/* The lit vertex record fn_8c0757c8 reads. g_meshLightTexFn writes its two colours at the start; g_meshColorFn
 * writes at +0x18, and the words there (the UVs fn_8c0757c8 uses) overlap its output. */
typedef struct LitVertex {
    ColorRgbF light[LIB_LIGHT_OUT_COUNT]; /* 0x00 */
    ColorRgbF flat;                       /* 0x18 */
} LitVertex; /* 0x24 bytes */

/* Calls a vertex function: the flag and three screen points as integer arguments, fr4 as a float. */
static u32 callVertexFn(u32 target, u32 flag, ScreenPoint *a, ScreenPoint *b, ScreenPoint *c, f32 fr4)
{
    u32 (*fn)(u32, u32, u32, u32, f32) = (u32 (*)(u32, u32, u32, u32, f32))(uintptr_t)target;

    return fn(flag, (u32)(uintptr_t)a, (u32)(uintptr_t)b, (u32)(uintptr_t)c, fr4);
}

/* Computes the colours of one strip vertex into its record: the flat colour at +0x18, the lit texel colours at the start. */
static void shadeStripVertex(u32 colorFn, MeshLightFn lightTexFn, LitVertex *vertex,
                             u32 outAddr, const StripVert *v, const Vec3 *positions, const Vec3 *normals)
{
    const Vec3 *normal = normals + v->normal;

    ((MeshLightFn)(uintptr_t)colorFn)(&vertex->flat, (const Vec3 *)(uintptr_t)outAddr, normal);
    lightTexFn(vertex->light, positions + v->vertex, normal);
}

/* Sends one screen point with its lit record to the TA. */
static void emitVertex(ScreenPoint *point, LitVertex *vertex)
{
    fn_8c0757c8((s32)(uintptr_t)point, (u32)(uintptr_t)vertex);
}

/* Writes the end-of-strip vertex word just below the TA write pointer. */
static void writeStripEnd(void)
{
    u32 *ta = (u32 *)(uintptr_t)(sh4_r(14) - 0x40u);

    *ta = PVR_PCW_VERTEX_END;
}

/* Builds a triangle strip from count vertices (the entries of verts) into the TA, shading each vertex. */
void fn_8c0728c8(u32 param_1, s32 param_2, s32 param_3, f32 param_fr4)
{
    StripVert *verts = (StripVert *)(uintptr_t)param_1;
    ScreenPoint *screen = g_meshScreenPoints;
    Vec3 *positions = g_meshPositions;
    Vec3 *normals = g_meshNormals;
    StripVert *cur = verts + 1;
    ScreenPoint *prev = screen + verts[0].vertex;
    ScreenPoint *last = screen + cur->vertex;
    ScreenPoint *oldest;
    ScreenPoint *middle;
    ScreenPoint *newest;
    LitVertex litVertex;
    u32 outCursor = (u32)param_2 + 8u;
    u32 phase = 0u;
    u32 flip = 1u;
    u32 ret;
    s32 remaining = param_3 - 2;

    while (remaining > 0) {
        cur = cur + 1;
        flip ^= 1u;
        phase = (u32)((s32)phase >> 1);
        oldest = prev;
        outCursor += 8u;
        newest = screen + cur->vertex;
        prev = last;
        last = newest;
        ret = callVertexFn(g_meshVertexFns[0], flip, oldest, prev, last, param_fr4);
        if (ret != 0u) {
            remaining--;
            continue;
        }

        if (phase == 0u) {
            shadeStripVertex(g_meshColorFn, g_meshLightTexFn, &litVertex,
                             outCursor - 16u, cur - 2, positions, normals);
        }
        emitVertex(oldest, &litVertex);
        shadeStripVertex(g_meshColorFn, g_meshLightTexFn, &litVertex,
                         outCursor - 8u, cur - 1, positions, normals);
        emitVertex(prev, &litVertex);
        phase = 2u;

        for (;;) {
            shadeStripVertex(g_meshColorFn, g_meshLightTexFn, &litVertex,
                             outCursor, cur, positions, normals);
            emitVertex(last, &litVertex);

            remaining--;
            if (remaining == 0) {
                writeStripEnd();
                return;
            }

            cur = cur + 1;
            flip ^= 1u;
            middle = prev;
            outCursor += 8u;
            newest = screen + cur->vertex;
            prev = last;
            last = newest;
            ret = callVertexFn(g_meshVertexFns[0], flip, middle, prev, last, param_fr4);
            if (ret == 0u) {
                continue;
            }
            writeStripEnd();
            break;
        }

        remaining--;
    }
}
