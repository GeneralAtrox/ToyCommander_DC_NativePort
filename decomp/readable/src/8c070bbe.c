#include "game.h"

/* 4 when the screen point is behind the near plane (its w bits are negative), else 0. */
static u32 behind_bit(const ScreenPoint *pt)
{
    if ((s32)pt->w.bits < 0) {
        return 4u;
    }
    return 0u;
}

/* Colour of a vertex: position and normal are indices into the mesh arrays. */
static void light_vertex(ColorRgbF *out, u32 vertex, u32 normal)
{
    g_meshLightFn(out, g_meshPositions + vertex, g_meshNormals + normal);
}

/* Sends one vertex (screen point and colour) to the TA. */
static void emit_vertex(const ScreenPoint *pt, const ColorRgbF *rgb)
{
    Lib_VtxEmitColorF((const f32 *)pt, (const f32 *)rgb);
}

/* Lib_ClipStripColorCrossNear takes its arguments as (r4, r6, r7, r5). */
static void strip_edge(const void *vert_a, const void *col_a, const void *vert_b, const void *col_b)
{
    Lib_ClipStripColorCrossNear(vert_a, col_a, vert_b, col_b);
}

/* g_meshVertexFns[0]: the test of a triangle given by its three screen points. */
static u32 call_screen_fn(u32 flip, const ScreenPoint *a, const ScreenPoint *b, const ScreenPoint *c)
{
    u32 fn = g_meshVertexFns[0];

    return ((u32 (*)(u32, u32, u32, u32))(uintptr_t)fn)(flip, (u32)(uintptr_t)a, (u32)(uintptr_t)b, (u32)(uintptr_t)c);
}

/* g_meshVertexFns[1]: the test of a triangle given by its three vertex indices. */
static u32 call_index_fn(u32 flip, u32 a, u32 b, u32 c)
{
    u32 fn = g_meshVertexFns[1];

    return ((u32 (*)(u32, u32, u32, u32))(uintptr_t)fn)(flip, a, b, c);
}

/* Marks the last vertex written to the TA as the end of the strip. */
static void end_strip(void)
{
    *(u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
}

/* Skips one TA slot that nothing wrote. The store queue still holds the block sent 0x40 bytes earlier, so
 * that block is copied into the slot first. */
static void skip_slot(void)
{
    u32 slot = sh4_r(14);
    u32 i;

    if (slot >= 0xe0000000u && slot < 0xe4000000u) {
        for (i = 0; i < PVR_VERTEX_SIZE; i += 4u) {
            *(u32 *)(uintptr_t)(slot + i) = *(u32 *)(uintptr_t)(slot - 0x40u + i);
        }
    }
    sh4_set_r(14, slot + PVR_VERTEX_SIZE);
}

/* Draws a triangle strip of param_3 vertices. param_1 points at the (vertex, normal) index records. Each
 * triangle is culled, lit and sent to the TA at r14; vertices behind the near plane are clipped away. */
void Lib_MeshDrawStrip(const void *strip, s32 reserved, s32 vertexCount)
{
    u32 param_1 = (u32)(uintptr_t)strip;
    enum {
        STEP_ADVANCE,
        STEP_EMIT,
        STEP_FRONT,
        STEP_TAIL,
        STEP_EDGES,
        STEP_COUNT,
        STEP_WINDOW,
        STEP_SKIP,
        STEP_DONE
    };
    ColorRgbF colors[3];
    ColorRgbF *col_old = &colors[0];
    ColorRgbF *col_mid = &colors[1];
    ColorRgbF *col_cur = &colors[2];
    ColorRgbF *col_tmp;
    const u16 *strip_local = (const u16 *)(uintptr_t)param_1;
    ScreenPoint *vert_old = 0;
    ScreenPoint *vert_mid;
    ScreenPoint *vert_cur;
    ScreenPoint *vert_next = 0;
    u32 code;
    u32 flip = 1u;
    u32 visible = 0u;
    u32 keep = 0u;
    u32 edge_code = 0u;
    u32 rejected = 0u;
    s32 count;
    u32 light_flags = 0u;
    int state;

    (void)reserved;

    vert_mid = &g_meshScreenPoints[strip_local[0]];
    strip_local += 2;
    vert_cur = &g_meshScreenPoints[strip_local[0]];
    code = (behind_bit(vert_mid) >> 1) | behind_bit(vert_cur);

    count = vertexCount - 2;
    state = (count > 0) ? STEP_ADVANCE : STEP_DONE;
    while (state != STEP_DONE) {
        switch (state) {
        case STEP_ADVANCE:
            flip ^= 1u;
            strip_local += 2;
            light_flags >>= 1;
            vert_old = vert_mid;
            vert_mid = vert_cur;
            vert_cur = &g_meshScreenPoints[strip_local[0]];
            col_tmp = col_old;
            col_old = col_mid;
            col_mid = col_tmp;
            code = (code >> 1) | behind_bit(vert_cur);
            if (code == 7u) {
                state = STEP_SKIP;
                break;
            }
            if (code == 0u) {
                rejected = call_screen_fn(flip, vert_old, vert_mid, vert_cur);
            } else {
                rejected = call_index_fn(flip, strip_local[-4], strip_local[-2], strip_local[0]);
            }
            state = (rejected != 0u) ? STEP_SKIP : STEP_EMIT;
            break;

        case STEP_EMIT:
            if ((light_flags & 1u) == 0u) {
                light_vertex(col_old, strip_local[-4], strip_local[-3]);
            }
            if ((light_flags & 2u) == 0u) {
                light_vertex(col_mid, strip_local[-2], strip_local[-1]);
            }
            light_flags = 3u;
            switch (code & 3u) {
            case 0u:
                emit_vertex(vert_old, col_old);
                emit_vertex(vert_mid, col_mid);
                state = (code == 0u) ? STEP_FRONT : STEP_TAIL;
                break;
            case 1u:
                strip_edge(vert_old, col_old, vert_mid, col_mid);
                emit_vertex(vert_mid, col_mid);
                state = STEP_TAIL;
                break;
            case 2u:
                emit_vertex(vert_old, col_old);
                strip_edge(vert_mid, col_mid, vert_old, col_old);
                state = STEP_TAIL;
                break;
            default:
                state = STEP_TAIL;
                break;
            }
            break;

        case STEP_FRONT:
            light_vertex(col_old, strip_local[0], strip_local[1]);
            emit_vertex(vert_cur, col_old);
            count -= 1;
            if (count == 0) {
                end_strip();
                state = STEP_DONE;
                break;
            }
            flip ^= 1u;
            strip_local += 2;
            vert_old = vert_mid;
            vert_mid = vert_cur;
            vert_cur = &g_meshScreenPoints[strip_local[0]];
            col_tmp = col_old;
            col_old = col_mid;
            col_mid = col_tmp;
            code = (code >> 1) | behind_bit(vert_cur);
            if (code != 0u) {
                rejected = call_index_fn(flip, strip_local[-4], strip_local[-2], strip_local[0]);
            } else {
                rejected = call_screen_fn(flip, vert_old, vert_mid, vert_cur);
            }
            if (rejected != 0u) {
                end_strip();
                state = STEP_SKIP;
            } else if (code != 0u) {
                state = STEP_TAIL;
            } else {
                state = STEP_FRONT;
            }
            break;

        case STEP_TAIL:
            visible = 1u;
            light_vertex(col_cur, strip_local[0], strip_local[1]);
            edge_code = code;
            if (count != 1) {
                vert_next = &g_meshScreenPoints[strip_local[2]];
                code = (code >> 1) | behind_bit(vert_next);
                if (code != 7u) {
                    if (code == 0u) {
                        rejected = call_screen_fn(flip ^ 1u, vert_mid, vert_cur, vert_next);
                    } else {
                        rejected = call_index_fn(flip ^ 1u, strip_local[-2], strip_local[0], strip_local[2]);
                    }
                    if (rejected == 0u) {
                        visible = 0u;
                    }
                }
            }
            state = STEP_EDGES;
            break;

        case STEP_EDGES:
            keep = visible;
            switch (edge_code) {
            case 2u:
                emit_vertex(vert_cur, col_cur);
                strip_edge(vert_mid, col_mid, vert_cur, col_cur);
                if (visible == 0u) {
                    skip_slot();
                }
                break;
            case 3u:
                strip_edge(vert_old, col_old, vert_cur, col_cur);
                strip_edge(vert_mid, col_mid, vert_cur, col_cur);
                emit_vertex(vert_cur, col_cur);
                break;
            case 4u:
                strip_edge(vert_cur, col_cur, vert_old, col_old);
                if (visible == 0u) {
                    skip_slot();
                }
                /* falls through */
            case 5u:
                strip_edge(vert_cur, col_cur, vert_mid, col_mid);
                break;
            case 6u:
                strip_edge(vert_cur, col_cur, vert_old, col_old);
                keep = 1u;
                break;
            default:
                strip_edge(vert_old, col_old, vert_cur, col_cur);
                if (visible == 0u) {
                    skip_slot();
                }
                emit_vertex(vert_cur, col_cur);
                break;
            }
            state = STEP_COUNT;
            break;

        case STEP_COUNT:
            count -= 1;
            if (count == 0) {
                end_strip();
                state = STEP_DONE;
            } else {
                state = STEP_WINDOW;
            }
            break;

        case STEP_WINDOW:
            flip ^= 1u;
            strip_local += 2;
            vert_old = vert_mid;
            vert_mid = vert_cur;
            vert_cur = vert_next;
            col_tmp = col_old;
            col_old = col_mid;
            col_mid = col_cur;
            col_cur = col_tmp;
            if (keep == 0u) {
                state = (code != 0u) ? STEP_TAIL : STEP_FRONT;
            } else {
                end_strip();
                if (visible != 0u || code == 7u) {
                    state = STEP_SKIP;
                } else {
                    state = STEP_TAIL;
                }
            }
            break;

        case STEP_SKIP:
            count -= 1;
            if (count <= 0) {
                state = STEP_DONE;
            } else {
                state = STEP_ADVANCE;
            }
            break;

        default:
            state = STEP_DONE;
            break;
        }
    }
}
