#include "game.h"

/* Strip triangle test (g_meshVertexFns[0]): registers take the parity and three corners; the stack words, as the
 * original stores them, are the last corner, the parity, the vertex index, the colour words and two words this
 * function never writes (passed as zero). Returns nonzero when the triangle is skipped. */
typedef u32 (*StripTestFn)(u32 parity, u32 oldest, u32 prev, u32 last, ...);

static u32 test_triangle(u32 parity, const ScreenPoint *a, const ScreenPoint *b, const ScreenPoint *c, u32 index,
                         const ColorRgbF *colour)
{
    StripTestFn test = (StripTestFn)(uintptr_t)g_meshVertexFns[0];
    const u32 *colour_bits = (const u32 *)colour;
    u32 last = (u32)(uintptr_t)c;

    return test(parity, (u32)(uintptr_t)a, (u32)(uintptr_t)b, last,
                last, parity, index, colour_bits[0], colour_bits[1], colour_bits[2], 0u, 0u);
}

/* Lights the corner of a vertex reference: ref[0] is the position index, ref[1] the normal index. */
static void light_corner(ColorRgbF *colour, const u16 *ref)
{
    g_meshLightFn(colour, g_meshPositions + ref[0], g_meshNormals + ref[1]);
}

static void emit_corner(const ScreenPoint *point, const ColorRgbF *colour)
{
    Lib_VtxEmitColorF((const f32 *)point, (const f32 *)colour);
}

/* Ends the strip: the last TA vertex written gets the end-of-strip control word. */
static void end_strip(void)
{
    *(u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
}

/* Emits a triangle strip. param_1 is a list of vertex references (position index, normal index), param_3 the
 * vertex count, param_2 the base of the index passed to the test. Each triangle is tested; a visible one has
 * its corners lit and emitted, and a run of visible triangles shares one strip that ends at the first skipped one. */
void Shape_EmitStrip(u32 vertexRefs, s32 indexBase, s32 vertexCount)
{
    const u16 *ref = (const u16 *)(uintptr_t)vertexRefs;
    ColorRgbF colour = { 0.0f, 0.0f, 0.0f };
    ScreenPoint *oldest = 0;
    ScreenPoint *prev;
    ScreenPoint *last;
    u32 parity = 1u;
    u32 index = (u32)indexBase + 8u;
    /* Nonzero while the oldest corner of the next triangle keeps the colour already lit; halves each triangle. */
    u32 reuseColour = 0u;
    s32 remaining = vertexCount - 2;

    prev = g_meshScreenPoints + ref[0];
    ref += 2;
    last = g_meshScreenPoints + ref[0];

    while (remaining > 0) {
        ref += 2;
        parity ^= 1u;
        oldest = prev;
        reuseColour >>= 1;
        index += 8u;
        prev = last;
        last = g_meshScreenPoints + ref[0];

        if (test_triangle(parity, oldest, prev, last, index, &colour) != 0u) {
            remaining--;
            continue;
        }

        if (reuseColour == 0u) {
            light_corner(&colour, ref - 4);
        }
        emit_corner(oldest, &colour);
        light_corner(&colour, ref - 2);
        emit_corner(prev, &colour);
        reuseColour = 2u;

        /* Visible triangles that follow only add their newest corner. */
        for (;;) {
            light_corner(&colour, ref);
            emit_corner(last, &colour);
            remaining--;
            if (remaining == 0) {
                end_strip();
                return;
            }

            ref += 2;
            parity ^= 1u;
            index += 8u;
            oldest = prev;
            prev = last;
            last = g_meshScreenPoints + ref[0];
            if (test_triangle(parity, oldest, prev, last, index, &colour) == 0u) {
                continue;
            }

            end_strip();
            break;
        }
        remaining--;
    }
}
