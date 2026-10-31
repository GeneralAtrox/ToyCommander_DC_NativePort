#include "game.h"

/* One vertex-test entry of g_meshVertexFns: (parity, a, b, c) in r4..r7. */
typedef u32 (*MeshVertexTestFn)(u32 parity, u32 a, u32 b, u32 c);

/* The screen point at a u16 index of the strip. */
static ScreenPoint *screen_point_at(u16 index)
{
    return g_meshScreenPoints + index;
}

/* 4 when the point is behind the camera (its depth word is negative), else 0. */
static u32 behind_bit(const ScreenPoint *point)
{
    if ((s32)point->w.bits < 0) {
        return 4u;
    }
    return 0u;
}

/* The TA write pointer is r14, and the emitting callees advance it themselves, so it is never cached:
 * every store reads sh4_r(14) at that point. */
static void emit_vertex(const ScreenPoint *point, const ColorRgbF *colour)
{
    Lib_VtxEmitColorF(&point->depth, &colour->r);
}

/* Lib_ClipStripEmitNearRay takes its arguments in r4, r6, r7 and r5. */
static void emit_pair(const ScreenPoint *a, const ColorRgbF *colour_a,
                      const ScreenPoint *b, const ColorRgbF *colour_b)
{
    Lib_ClipStripEmitNearRay((void *)a, (void *)colour_a, (void *)b, (void *)colour_b);
}

/* Runs a vertex test from g_meshVertexFns on three consecutive points; nonzero means rejected. */
static u32 vertex_test(u32 test_fn, u32 parity,
                       const ScreenPoint *a, const ScreenPoint *b, const ScreenPoint *c)
{
    MeshVertexTestFn test = (MeshVertexTestFn)(uintptr_t)test_fn;

    return test(parity, (u32)(uintptr_t)a, (u32)(uintptr_t)b, (u32)(uintptr_t)c);
}

/* Marks the last vertex written (one slot back) as the end of the strip. */
static void end_strip(void)
{
    *(u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
}

/* pref @r14; add #0x20,r14: the slot at r14 was never stored to by the original, so the store queue still holds
 * the block it sent 0x40 bytes earlier. That block is copied back, then r14 advances. */
static void store_queue_advance(void)
{
    u32 slot = sh4_r(14);
    u32 *dst = (u32 *)(uintptr_t)slot;
    const u32 *src = (const u32 *)(uintptr_t)(slot - 0x40u);
    u32 i;

    /* pref only has an effect inside the store-queue window (0xe0000000..0xe3ffffff). */
    if ((slot & 0xfc000000u) == 0xe0000000u) {
        for (i = 0u; i < 8u; i += 1u) {
            dst[i] = src[i];
        }
    }
    sh4_set_r(14, slot + PVR_VERTEX_SIZE);
}

static void swap_colours(ColorRgbF **first, ColorRgbF **second)
{
    ColorRgbF *tmp = *first;

    *first = *second;
    *second = tmp;
}

static void rotate_colours(ColorRgbF **a, ColorRgbF **b, ColorRgbF **c)
{
    ColorRgbF *first = *a;

    *a = *b;
    *b = *c;
    *c = first;
}

/* Emits a triangle strip of a mesh. The points are g_meshScreenPoints entries picked by the u16 index stream
 * at param_1, and each point's colour is a packed word of g_meshScratchBase. Triangles whose three points are
 * all behind the camera are skipped. Each emitted point is written to the TA stream as one vertex; the last
 * vertex of the strip gets the end-of-strip word. */
void Mesh_EmitStrip(u32 indexStream, s32 reserved, s32 indexCount)
{
    enum {
        STRIP_STEP,
        STRIP_CULL,
        STRIP_FAN_PAIR,
        STRIP_PAIR_1,
        STRIP_PAIR_2,
        STRIP_FAN_TAIL,
        STRIP_FAN_ADVANCE,
        STRIP_TRIANGLE_TAIL,
        STRIP_LOOKAHEAD,
        STRIP_SWITCH,
        STRIP_KIND_2,
        STRIP_KIND_3,
        STRIP_KIND_4,
        STRIP_KIND_5,
        STRIP_KIND_6,
        STRIP_KIND_OTHER,
        STRIP_NEXT,
        STRIP_LOOP_ADVANCE,
        STRIP_COUNT_DOWN,
        STRIP_DONE
    };

    ColorRgbF rgb[3] = {0};
    ColorRgbF *colour_a = &rgb[0];
    ColorRgbF *colour_b = &rgb[1];
    ColorRgbF *colour_c = &rgb[2];
    u16 *index_cursor = (u16 *)(uintptr_t)indexStream;
    u32 *colour_cursor = (u32 *)(g_meshScratchBase + 4);
    ScreenPoint *prev2 = 0;
    ScreenPoint *prev1 = 0;
    ScreenPoint *newest = 0;
    ScreenPoint *ahead = 0;
    u32 clip_window = 0u;
    u32 colour_cached = 0u;
    u32 parity = 1u;
    u32 rejected = 0u;
    u32 close_strip = 0u;
    u32 kind = 0u;
    s32 remaining = indexCount - 2;
    int state;

    /* param_2 is only ever advanced by the original and never read. */
    (void)reserved;

    prev1 = screen_point_at(index_cursor[0]);
    index_cursor += 2;
    newest = screen_point_at(index_cursor[0]);
    clip_window = (behind_bit(prev1) >> 1u) | behind_bit(newest);

    state = (remaining > 0) ? STRIP_STEP : STRIP_DONE;
    while (state != STRIP_DONE) {
        switch (state) {
        case STRIP_STEP:
            colour_cursor += 1;
            parity ^= 1u;
            index_cursor += 2;
            prev2 = prev1;
            prev1 = newest;
            newest = screen_point_at(index_cursor[0]);
            swap_colours(&colour_a, &colour_b);
            colour_cached >>= 1u;
            clip_window = (clip_window >> 1u) | behind_bit(newest);
            state = (clip_window == 7u) ? STRIP_COUNT_DOWN : STRIP_CULL;
            break;

        case STRIP_CULL:
            if (vertex_test((clip_window == 0u) ? g_meshVertexFns[0] : g_meshVertexFns[2],
                            parity, prev2, prev1, newest) != 0u) {
                state = STRIP_COUNT_DOWN;
                break;
            }
            if ((colour_cached & 1u) == 0u) {
                Color_UnpackRgb(colour_cursor[-2], colour_a);
            }
            if ((colour_cached & 2u) == 0u) {
                Color_UnpackRgb(colour_cursor[-1], colour_b);
            }
            colour_cached = 3u;
            if ((clip_window & 3u) == 0u) {
                state = STRIP_FAN_PAIR;
            } else if ((clip_window & 3u) == 1u) {
                state = STRIP_PAIR_1;
            } else if ((clip_window & 3u) == 2u) {
                state = STRIP_PAIR_2;
            } else {
                state = STRIP_TRIANGLE_TAIL;
            }
            break;

        case STRIP_FAN_PAIR:
            emit_vertex(prev2, colour_a);
            emit_vertex(prev1, colour_b);
            state = (clip_window == 0u) ? STRIP_FAN_TAIL : STRIP_TRIANGLE_TAIL;
            break;

        case STRIP_PAIR_1:
            emit_pair(prev2, colour_a, prev1, colour_b);
            emit_vertex(prev1, colour_b);
            state = STRIP_TRIANGLE_TAIL;
            break;

        case STRIP_PAIR_2:
            emit_vertex(prev2, colour_a);
            emit_pair(prev1, colour_b, prev2, colour_a);
            state = STRIP_TRIANGLE_TAIL;
            break;

        case STRIP_FAN_TAIL:
            Color_UnpackRgb(*colour_cursor, colour_a);
            emit_vertex(newest, colour_a);
            remaining -= 1;
            if (remaining == 0) {
                end_strip();
                state = STRIP_DONE;
            } else {
                state = STRIP_FAN_ADVANCE;
            }
            break;

        case STRIP_FAN_ADVANCE:
            colour_cursor += 1;
            parity ^= 1u;
            index_cursor += 2;
            prev2 = prev1;
            prev1 = newest;
            newest = screen_point_at(index_cursor[0]);
            swap_colours(&colour_a, &colour_b);
            clip_window = (clip_window >> 1u) | behind_bit(newest);
            if (vertex_test((clip_window == 0u) ? g_meshVertexFns[0] : g_meshVertexFns[2],
                            parity, prev2, prev1, newest) != 0u) {
                end_strip();
                state = STRIP_COUNT_DOWN;
            } else {
                state = (clip_window == 0u) ? STRIP_FAN_TAIL : STRIP_TRIANGLE_TAIL;
            }
            break;

        case STRIP_TRIANGLE_TAIL:
            rejected = 1u;
            kind = clip_window;
            Color_UnpackRgb(*colour_cursor, colour_c);
            state = (remaining - 1 == 0) ? STRIP_SWITCH : STRIP_LOOKAHEAD;
            break;

        case STRIP_LOOKAHEAD:
            ahead = screen_point_at(index_cursor[2]);
            clip_window = (clip_window >> 1u) | behind_bit(ahead);
            if (clip_window != 7u) {
                u32 test_fn = (clip_window == 0u) ? g_meshVertexFns[0] : g_meshVertexFns[2];

                rejected = (vertex_test(test_fn, parity ^ 1u, prev1, newest, ahead) != 0u);
            }
            state = STRIP_SWITCH;
            break;

        case STRIP_SWITCH:
            close_strip = rejected;
            switch (kind) {
            case 2u:
                state = STRIP_KIND_2;
                break;
            case 3u:
                state = STRIP_KIND_3;
                break;
            case 4u:
                state = STRIP_KIND_4;
                break;
            case 5u:
                state = STRIP_KIND_5;
                break;
            case 6u:
                state = STRIP_KIND_6;
                break;
            default:
                state = STRIP_KIND_OTHER;
                break;
            }
            break;

        case STRIP_KIND_2:
            emit_vertex(newest, colour_c);
            emit_pair(prev1, colour_b, newest, colour_c);
            if (rejected == 0u) {
                store_queue_advance();
            }
            state = STRIP_NEXT;
            break;

        case STRIP_KIND_3:
            emit_pair(prev2, colour_a, newest, colour_c);
            emit_pair(prev1, colour_b, newest, colour_c);
            emit_vertex(newest, colour_c);
            state = STRIP_NEXT;
            break;

        case STRIP_KIND_4:
            emit_pair(newest, colour_c, prev2, colour_a);
            if (rejected == 0u) {
                store_queue_advance();
            }
            state = STRIP_KIND_5;
            break;

        case STRIP_KIND_5:
            emit_pair(newest, colour_c, prev1, colour_b);
            state = STRIP_NEXT;
            break;

        case STRIP_KIND_6:
            emit_pair(newest, colour_c, prev2, colour_a);
            close_strip = 1u;
            state = STRIP_NEXT;
            break;

        case STRIP_KIND_OTHER:
            emit_pair(prev2, colour_a, newest, colour_c);
            if (rejected == 0u) {
                store_queue_advance();
            }
            emit_vertex(newest, colour_c);
            state = STRIP_NEXT;
            break;

        case STRIP_NEXT:
            remaining -= 1;
            if (remaining == 0) {
                end_strip();
                state = STRIP_DONE;
            } else {
                state = STRIP_LOOP_ADVANCE;
            }
            break;

        case STRIP_LOOP_ADVANCE:
            colour_cursor += 1;
            parity ^= 1u;
            index_cursor += 2;
            prev2 = prev1;
            prev1 = newest;
            newest = ahead;
            rotate_colours(&colour_a, &colour_b, &colour_c);
            if (close_strip == 0u) {
                state = (clip_window != 0u) ? STRIP_TRIANGLE_TAIL : STRIP_FAN_TAIL;
            } else {
                end_strip();
                if (rejected != 0u || clip_window == 7u) {
                    state = STRIP_COUNT_DOWN;
                } else {
                    state = STRIP_TRIANGLE_TAIL;
                }
            }
            break;

        case STRIP_COUNT_DOWN:
            remaining -= 1;
            state = (remaining > 0) ? STRIP_STEP : STRIP_DONE;
            break;

        default:
            state = STRIP_DONE;
            break;
        }
    }

    /* The colour cursor's next word is where the next call starts. */
    g_meshScratchBase = (u8 *)(colour_cursor + 1);
}
