#include "game.h"

/* Calls a strip vertex function (g_meshVertexFns) with raw register arguments and the float argument. */
static u32 call_vertex_fn(u32 target, u32 a, u32 b, u32 c, u32 d, f32 f4)
{
    return ((u32 (*)(u32, u32, u32, u32, f32))(uintptr_t)target)(a, b, c, d, f4);
}

/* Computes a vertex colour through g_meshColorFn (a MeshLightFn held as an address). */
static void shade_colour_fn(ColorRgbF *out, const Vec3 *pos, const Vec3 *normal)
{
    ((MeshLightFn)(uintptr_t)g_meshColorFn)(out, pos, normal);
}

static u32 guest_addr(const void *p)
{
    return (u32)(uintptr_t)p;
}

/* Writes the end-of-strip vertex word (PCW) at the TA write pointer. The callees advance r14, so it is read here. */
static void end_strip(void)
{
    *(u32 *)(uintptr_t)(sh4_r(14) - 0x40u) = PVR_PCW_VERTEX_END;
}

/* Walks a triangle strip. Each record is 4 bytes: a screen point index and a normal index (u16 each). The last
 * three screen points and the three colour buffers are kept as a window while the strip advances. Each new vertex is
 * clip-coded, lit and submitted to the TA; the end of a strip is written as a PCW. */
void Lib_ClipStripWalkIndexed(u32 recordAddr, u32 taCursor, u32 recordCount, f32 alpha)
{
    enum {
        ST_CHECK,
        ST_ADVANCE,
        ST_TAIL,
        ST_FAST,
        ST_FAST_ADVANCE,
        ST_FAST_VTX1,
        ST_ROTATE,
        ST_RESUME
    };
    u8 colour_buf[0x60];
    u8 *colour_a;
    u8 *colour_b;
    u8 *colour_c;
    u8 *spare;
    u16 *rec;
    ScreenPoint *pt_older = 0;
    ScreenPoint *pt_prev = 0;
    ScreenPoint *pt_cur = 0;
    ScreenPoint *pt_new = 0;
    u32 cursor;
    u32 parity;
    u32 draw_flags = 0;
    u32 clip_code = 0;
    u32 visible = 0;
    u32 strip_visible = 0;
    u32 code_before = 0;
    u32 result = 0;
    s32 remaining;
    int state;

    colour_a = colour_buf;
    colour_b = colour_buf + 0x20;
    colour_c = colour_buf + 0x40;

    rec = (u16 *)(uintptr_t)recordAddr;
    pt_prev = g_meshScreenPoints + rec[0];
    if ((s32)pt_prev->w.bits < 0) {
        visible = 4;
    }
    rec += 2;
    pt_cur = g_meshScreenPoints + rec[0];
    clip_code = visible >> 1;
    if ((s32)pt_cur->w.bits < 0) {
        clip_code |= 4;
    }
    cursor = taCursor + 8;
    parity = 1;
    remaining = (s32)(recordCount - 2);
    state = ST_CHECK;

    for (;;) {
        switch (state) {
        case ST_CHECK:
            if (remaining <= 0) {
                return;
            }
            state = ST_ADVANCE;
            break;

        case ST_ADVANCE:
            parity ^= 1;
            cursor += 8;
            rec += 2;
            pt_older = pt_prev;
            pt_prev = pt_cur;
            pt_cur = g_meshScreenPoints + rec[0];
            spare = colour_a;
            colour_a = colour_b;
            colour_b = spare;
            draw_flags = (u32)((s32)draw_flags >> 1);
            clip_code >>= 1;
            if ((s32)pt_cur->w.bits < 0) {
                clip_code |= 4;
            }
            if (clip_code == 7) {
                remaining--;
                state = ST_CHECK;
                break;
            }
            if (clip_code == 0) {
                result = call_vertex_fn(g_meshVertexFns[0], parity, guest_addr(pt_older), guest_addr(pt_prev),
                                        guest_addr(pt_cur), alpha);
            } else {
                result = call_vertex_fn(g_meshVertexFns[1], parity, rec[-4], rec[-2], rec[0], alpha);
            }
            if (result != 0) {
                remaining--;
                state = ST_CHECK;
                break;
            }

            /* Shade the two vertices before the new one (colour A is added, colour B modulates). */
            if ((draw_flags & 1) == 0) {
                shade_colour_fn((ColorRgbF *)(colour_a + 0x18), (const Vec3 *)(uintptr_t)(cursor - 0x10u),
                                g_meshNormals + rec[-3]);
                g_meshLightTexFn((ColorRgbF *)colour_a, g_meshPositions + rec[-4], g_meshNormals + rec[-3]);
            }
            if ((draw_flags & 2) == 0) {
                shade_colour_fn((ColorRgbF *)(colour_b + 0x18), (const Vec3 *)(uintptr_t)(cursor - 8u),
                                g_meshNormals + rec[-1]);
                g_meshLightTexFn((ColorRgbF *)colour_b, g_meshPositions + rec[-2], g_meshNormals + rec[-1]);
            }

            draw_flags = 3;
            switch (clip_code & 3) {
            case 0:
                Lib_VtxEmitPair((s32)guest_addr(pt_older), guest_addr(colour_a));
                Lib_VtxEmitPair((s32)guest_addr(pt_prev), guest_addr(colour_b));
                state = (clip_code == 0) ? ST_FAST : ST_TAIL;
                break;
            case 1:
                Lib_ClipStripTexNearHit(guest_addr(pt_older), guest_addr(colour_a), guest_addr(pt_prev), guest_addr(colour_b));
                Lib_VtxEmitPair((s32)guest_addr(pt_prev), guest_addr(colour_b));
                state = ST_TAIL;
                break;
            case 2:
                Lib_VtxEmitPair((s32)guest_addr(pt_older), guest_addr(colour_a));
                Lib_ClipStripTexNearHit(guest_addr(pt_prev), guest_addr(colour_b), guest_addr(pt_older), guest_addr(colour_a));
                state = ST_TAIL;
                break;
            default:
                state = ST_TAIL;
                break;
            }
            break;

        case ST_TAIL:
            visible = 1;
            code_before = clip_code;
            shade_colour_fn((ColorRgbF *)(colour_c + 0x18), (const Vec3 *)(uintptr_t)cursor, g_meshNormals + rec[1]);
            g_meshLightTexFn((ColorRgbF *)colour_c, g_meshPositions + rec[0], g_meshNormals + rec[1]);
            if (remaining != 1) {
                pt_new = g_meshScreenPoints + rec[2];
                clip_code >>= 1;
                if ((s32)pt_new->w.bits < 0) {
                    clip_code |= 4;
                }
                if (clip_code != 7) {
                    if (clip_code == 0) {
                        result = call_vertex_fn(g_meshVertexFns[0], parity ^ 1, guest_addr(pt_prev),
                                                guest_addr(pt_cur), guest_addr(pt_new), alpha);
                    } else {
                        result = call_vertex_fn(g_meshVertexFns[1], parity ^ 1, rec[-2], rec[0], rec[2], alpha);
                    }
                    if (result == 0) {
                        visible = 0;
                    }
                }
            }

            /* Emit the strip pieces that were waiting on this vertex's classification. */
            strip_visible = visible;
            switch (code_before) {
            case 2:
                Lib_VtxEmitPair((s32)guest_addr(pt_cur), guest_addr(colour_c));
                Lib_ClipStripTexNearHit(guest_addr(pt_prev), guest_addr(colour_b), guest_addr(pt_cur), guest_addr(colour_c));
                if (visible == 0) {
                    Lib_VtxRepeatPrevTex();
                }
                break;
            case 3:
                Lib_ClipStripTexNearHit(guest_addr(pt_older), guest_addr(colour_a), guest_addr(pt_cur), guest_addr(colour_c));
                Lib_ClipStripTexNearHit(guest_addr(pt_prev), guest_addr(colour_b), guest_addr(pt_cur), guest_addr(colour_c));
                Lib_VtxEmitPair((s32)guest_addr(pt_cur), guest_addr(colour_c));
                break;
            case 4:
                Lib_ClipStripTexNearHit(guest_addr(pt_cur), guest_addr(colour_c), guest_addr(pt_older), guest_addr(colour_a));
                if (visible == 0) {
                    Lib_VtxRepeatPrevTex();
                }
                Lib_ClipStripTexNearHit(guest_addr(pt_cur), guest_addr(colour_c), guest_addr(pt_prev), guest_addr(colour_b));
                break;
            case 5:
                Lib_ClipStripTexNearHit(guest_addr(pt_cur), guest_addr(colour_c), guest_addr(pt_prev), guest_addr(colour_b));
                break;
            case 6:
                Lib_ClipStripTexNearHit(guest_addr(pt_cur), guest_addr(colour_c), guest_addr(pt_older), guest_addr(colour_a));
                strip_visible = 1;
                break;
            default:
                Lib_ClipStripTexNearHit(guest_addr(pt_older), guest_addr(colour_a), guest_addr(pt_cur), guest_addr(colour_c));
                if (visible == 0) {
                    Lib_VtxRepeatPrevTex();
                }
                Lib_VtxEmitPair((s32)guest_addr(pt_cur), guest_addr(colour_c));
                break;
            }

            remaining--;
            if (remaining == 0) {
                end_strip();
                return;
            }
            state = ST_ROTATE;
            break;

        case ST_ROTATE:
            parity ^= 1;
            cursor += 8;
            rec += 2;
            pt_older = pt_prev;
            pt_prev = pt_cur;
            pt_cur = pt_new;
            spare = colour_a;
            colour_a = colour_b;
            colour_b = colour_c;
            colour_c = spare;
            if (strip_visible == 0) {
                state = ST_RESUME;
                break;
            }
            end_strip();
            if (visible != 0 || clip_code == 7) {
                remaining--;
                state = ST_CHECK;
                break;
            }
            state = ST_TAIL;
            break;

        case ST_RESUME:
            state = (clip_code != 0) ? ST_TAIL : ST_FAST;
            break;

        case ST_FAST:
            shade_colour_fn((ColorRgbF *)(colour_a + 0x18), (const Vec3 *)(uintptr_t)cursor, g_meshNormals + rec[1]);
            g_meshLightTexFn((ColorRgbF *)colour_a, g_meshPositions + rec[0], g_meshNormals + rec[1]);
            Lib_VtxEmitPair((s32)guest_addr(pt_cur), guest_addr(colour_a));
            remaining--;
            if (remaining == 0) {
                end_strip();
                return;
            }
            state = ST_FAST_ADVANCE;
            break;

        case ST_FAST_ADVANCE:
            parity ^= 1;
            cursor += 8;
            rec += 2;
            pt_older = pt_prev;
            pt_prev = pt_cur;
            pt_cur = g_meshScreenPoints + rec[0];
            spare = colour_a;
            colour_a = colour_b;
            colour_b = spare;
            clip_code >>= 1;
            if ((s32)pt_cur->w.bits < 0) {
                clip_code |= 4;
            }
            if (clip_code != 0) {
                state = ST_FAST_VTX1;
                break;
            }
            result = call_vertex_fn(g_meshVertexFns[0], parity, guest_addr(pt_older), guest_addr(pt_prev),
                                    guest_addr(pt_cur), alpha);
            if (result == 0) {
                state = ST_FAST;
                break;
            }
            end_strip();
            remaining--;
            state = ST_CHECK;
            break;

        case ST_FAST_VTX1:
            result = call_vertex_fn(g_meshVertexFns[1], parity, rec[-4], rec[-2], rec[0], alpha);
            if (result == 0) {
                state = ST_TAIL;
                break;
            }
            end_strip();
            remaining--;
            state = ST_CHECK;
            break;

        default:
            return;
        }
    }
}
