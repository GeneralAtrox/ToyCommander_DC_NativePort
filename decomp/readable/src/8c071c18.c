#include "game.h"

/* Strip functions and the per-vertex colour function are called through guest addresses held in globals. */
typedef u32 (*StripVertexFn)(u32 winding, u32 a, u32 b, u32 c, f32 fr4);
typedef void (*ColourVertexFn)(ColorRgbF *out, u32 vert, u32 normal, u32 extra, f32 fr4);

/* Steps of the strip walk. */
enum {
    STAGE_CHECK,
    STAGE_ADVANCE,
    STAGE_LIGHT_OLD,
    STAGE_LIGHT_MID,
    STAGE_SELECT,
    STAGE_BOTH_FRONT,
    STAGE_OLD_BEHIND,
    STAGE_MID_BEHIND,
    STAGE_LAST_VERTEX,
    STAGE_NEXT_WINDOW,
    STAGE_NEXT_BEHIND,
    STAGE_EMIT_NEW,
    STAGE_EMIT_CASES,
    STAGE_EMIT_DONE,
    STAGE_ADVANCE_NEXT,
    STAGE_BRANCH,
    STAGE_NEXT,
    STAGE_STRIP_END,
    STAGE_FINISH
};

/* A shade buffer is 0x20 bytes: its two unpacked colours at 0x00 and 0x0c, then the colour function's output
 * at 0x18 (the buffers overlap by design). */
enum {
    SHADE_BUF_STRIDE = 0x20,
    SHADE_LIT0 = 0x00,
    SHADE_LIT1 = 0x0c,
    SHADE_OUT = 0x18
};

static u32 guest_addr(const void *p)
{
    return (u32)(uintptr_t)p;
}

static ColorRgbF *shade_colour(u32 *buf, u32 offset)
{
    return (ColorRgbF *)(void *)((u8 *)buf + offset);
}

static ScreenPoint *screen_point(u32 index)
{
    return g_meshScreenPoints + index;
}

static Vec3 *mesh_normal(u32 index)
{
    return g_meshNormals + index;
}

static int point_behind(const ScreenPoint *point)
{
    return (s32)point->w.bits < 0;
}

/* Shifts the window of behind-the-near-plane flags and adds the newest point. */
static u32 shift_behind_mask(u32 mask, const ScreenPoint *newest)
{
    u32 shifted = mask >> 1;

    if (point_behind(newest)) {
        shifted |= 4u;
    }
    return shifted;
}

static u32 call_vertex_fn(u32 fn, u32 winding, const ScreenPoint *a, const ScreenPoint *b, const ScreenPoint *c,
                          f32 fr4)
{
    return ((StripVertexFn)(uintptr_t)fn)(winding, guest_addr(a), guest_addr(b), guest_addr(c), fr4);
}

static void call_colour_fn(u32 fn, ColorRgbF *out, u32 vert, const Vec3 *normal, u32 extra, f32 fr4)
{
    ((ColourVertexFn)(uintptr_t)fn)(out, vert, guest_addr(normal), extra, fr4);
}

/* Writes the PVR end-of-strip control word into the TA queue. The write pointer (r14) moves with every callee,
 * so it is read here, at the write. */
static void write_strip_end(void)
{
    *(u32 *)(uintptr_t)(sh4_r(14) - 0x40u) = PVR_PCW_VERTEX_END;
}

/* Walks one mesh part as a triangle strip. Each record is a screen point index and a normal index. Every vertex
 * is lit into one of three rotating buffers, and the flags of the last three points pick the triangles or
 * clipped spans to emit. The colour cursor is left at the scratch base for the next part. */
void Gfx_StripWalkTriangles(u32 ref, u32 count, u32 flags, f32 fr4)
{
    u32 shade_words[40] = {0};
    u32 saved_regs[6];
    u16 *ref_local;
    u32 *colour_cur;
    u32 vert_cur;
    s32 remaining;
    u32 winding;
    u32 filled;
    u32 window_mask;
    u32 old_mask = 0u;
    u32 ok;
    u32 ok_at_switch;
    u32 stale_arg;
    u32 next_winding = 0u;
    u32 vertex_fn;
    u32 *buf_a;
    u32 *buf_b;
    u32 *buf_c;
    u32 *buf_tmp;
    ScreenPoint *point_a = 0;
    ScreenPoint *point_b = 0;
    ScreenPoint *point_c = 0;
    ScreenPoint *point_next = 0;
    int stage;

    saved_regs[0] = sh4_r(13);
    saved_regs[1] = sh4_r(12);
    saved_regs[2] = sh4_r(11);
    saved_regs[3] = sh4_r(10);
    saved_regs[4] = sh4_r(9);
    saved_regs[5] = sh4_r(8);

    ref_local = (u16 *)(uintptr_t)ref;
    colour_cur = (u32 *)(g_meshScratchBase + 8);
    vert_cur = count + 8u;
    buf_a = shade_words;
    buf_b = shade_words + SHADE_BUF_STRIDE / 4;
    buf_c = shade_words + 2 * SHADE_BUF_STRIDE / 4;
    winding = 1u;
    filled = 0u;
    ok = 0u;
    ok_at_switch = 0u;
    stale_arg = 0u;
    vertex_fn = 0u;

    point_b = screen_point(ref_local[0]);
    ref_local += 2;
    point_c = screen_point(ref_local[0]);
    window_mask = (point_behind(point_b) ? 2u : 0u) | (point_behind(point_c) ? 4u : 0u);
    remaining = (s32)(flags - 2u);
    stage = STAGE_CHECK;

    for (;;) {
        switch (stage) {
        case STAGE_CHECK:
            if (remaining > 0) {
                stage = STAGE_ADVANCE;
            } else {
                stage = STAGE_FINISH;
            }
            break;

        case STAGE_ADVANCE:
            colour_cur += 2;
            winding ^= 1u;
            vert_cur += 8u;
            ref_local += 2;
            point_a = point_b;
            point_b = point_c;
            point_c = screen_point(ref_local[0]);
            buf_tmp = buf_a;
            buf_a = buf_b;
            buf_b = buf_tmp;
            filled = (filled >> 1) | (filled & 0x80000000u);
            window_mask = shift_behind_mask(window_mask, point_c);
            if (window_mask == 7u) {
                stage = STAGE_NEXT;
                break;
            }
            stale_arg = guest_addr(point_c);
            vertex_fn = (window_mask == 0u) ? g_meshVertexFns[0] : g_meshVertexFns[2];
            if (call_vertex_fn(vertex_fn, winding, point_a, point_b, point_c, fr4) != 0u) {
                stage = STAGE_NEXT;
            } else {
                stage = STAGE_LIGHT_OLD;
            }
            break;

        case STAGE_LIGHT_OLD:
            if ((filled & 1u) == 0u) {
                call_colour_fn(g_meshColorFn, shade_colour(buf_a, SHADE_OUT), vert_cur - 0x10u,
                               mesh_normal(ref_local[-3]), stale_arg, fr4);
                Color_UnpackRgb(colour_cur[-4], shade_colour(buf_a, SHADE_LIT0));
                Color_UnpackRgb(colour_cur[-3], shade_colour(buf_a, SHADE_LIT1));
            }
            stage = STAGE_LIGHT_MID;
            break;

        case STAGE_LIGHT_MID:
            if ((filled & 2u) == 0u) {
                call_colour_fn(g_meshColorFn, shade_colour(buf_b, SHADE_OUT), vert_cur - 8u,
                               mesh_normal(ref_local[-1]), stale_arg, fr4);
                Color_UnpackRgb(colour_cur[-2], shade_colour(buf_b, SHADE_LIT0));
                Color_UnpackRgb(colour_cur[-1], shade_colour(buf_b, SHADE_LIT1));
            }
            stage = STAGE_SELECT;
            break;

        case STAGE_SELECT:
            filled = 3u;
            switch (window_mask & 3u) {
            case 0u:
                stage = STAGE_BOTH_FRONT;
                break;
            case 1u:
                stage = STAGE_OLD_BEHIND;
                break;
            case 2u:
                stage = STAGE_MID_BEHIND;
                break;
            default:
                stage = STAGE_EMIT_NEW;
                break;
            }
            break;

        case STAGE_BOTH_FRONT:
            Lib_VtxEmitPair((s32)guest_addr(point_a), guest_addr(buf_a));
            Lib_VtxEmitPair((s32)guest_addr(point_b), guest_addr(buf_b));
            if (window_mask != 0u) {
                stage = STAGE_EMIT_NEW;
            } else {
                stage = STAGE_LAST_VERTEX;
            }
            break;

        case STAGE_OLD_BEHIND:
            stale_arg = guest_addr(buf_b);
            Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_a), (const LibClipPos *)(uintptr_t)guest_addr(buf_a), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_b), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_b));
            Lib_VtxEmitPair((s32)guest_addr(point_b), guest_addr(buf_b));
            stage = STAGE_EMIT_NEW;
            break;

        case STAGE_MID_BEHIND:
            Lib_VtxEmitPair((s32)guest_addr(point_a), guest_addr(buf_a));
            stale_arg = guest_addr(buf_a);
            Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_b), (const LibClipPos *)(uintptr_t)guest_addr(buf_b), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_a), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_a));
            stage = STAGE_EMIT_NEW;
            break;

        case STAGE_LAST_VERTEX:
            call_colour_fn(g_meshColorFn, shade_colour(buf_a, SHADE_OUT), vert_cur,
                           mesh_normal(ref_local[1]), stale_arg, fr4);
            Color_UnpackRgb(colour_cur[0], shade_colour(buf_a, SHADE_LIT0));
            Color_UnpackRgb(colour_cur[1], shade_colour(buf_a, SHADE_LIT1));
            Lib_VtxEmitPair((s32)guest_addr(point_c), guest_addr(buf_a));
            remaining -= 1;
            if (remaining != 0) {
                stage = STAGE_NEXT_WINDOW;
            } else {
                stage = STAGE_STRIP_END;
            }
            break;

        case STAGE_NEXT_WINDOW:
            colour_cur += 2;
            winding ^= 1u;
            vert_cur += 8u;
            ref_local += 2;
            point_a = point_b;
            point_b = point_c;
            point_c = screen_point(ref_local[0]);
            buf_tmp = buf_a;
            buf_a = buf_b;
            buf_b = buf_tmp;
            window_mask = shift_behind_mask(window_mask, point_c);
            if (window_mask != 0u) {
                stage = STAGE_NEXT_BEHIND;
                break;
            }
            stale_arg = guest_addr(point_c);
            if (call_vertex_fn(g_meshVertexFns[0], winding, point_a, point_b, point_c, fr4) == 0u) {
                stage = STAGE_LAST_VERTEX;
            } else {
                write_strip_end();
                stage = STAGE_NEXT;
            }
            break;

        case STAGE_NEXT_BEHIND:
            stale_arg = guest_addr(point_c);
            if (call_vertex_fn(g_meshVertexFns[2], winding, point_a, point_b, point_c, fr4) == 0u) {
                stage = STAGE_EMIT_NEW;
            } else {
                write_strip_end();
                stage = STAGE_NEXT;
            }
            break;

        case STAGE_EMIT_NEW:
            ok = 1u;
            old_mask = window_mask;
            call_colour_fn(g_meshColorFn, shade_colour(buf_c, SHADE_OUT), vert_cur,
                           mesh_normal(ref_local[1]), stale_arg, fr4);
            Color_UnpackRgb(colour_cur[0], shade_colour(buf_c, SHADE_LIT0));
            Color_UnpackRgb(colour_cur[1], shade_colour(buf_c, SHADE_LIT1));
            if (remaining != 1) {
                point_next = screen_point(ref_local[2]);
                window_mask = shift_behind_mask(window_mask, point_next);
                if (window_mask != 7u) {
                    next_winding = winding ^ 1u;
                    stale_arg = guest_addr(point_next);
                    vertex_fn = (window_mask == 0u) ? g_meshVertexFns[0] : g_meshVertexFns[2];
                    if (call_vertex_fn(vertex_fn, next_winding, point_b, point_c, point_next, fr4) == 0u) {
                        ok = 0u;
                    }
                }
            }
            stage = STAGE_EMIT_CASES;
            break;

        case STAGE_EMIT_CASES:
            ok_at_switch = ok;
            switch (old_mask) {
            case 2u:
                Lib_VtxEmitPair((s32)guest_addr(point_c), guest_addr(buf_c));
                stale_arg = guest_addr(buf_c);
                Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_b), (const LibClipPos *)(uintptr_t)guest_addr(buf_b), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_c), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_c));
                if (ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                break;
            case 3u:
                stale_arg = guest_addr(buf_c);
                Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_a), (const LibClipPos *)(uintptr_t)guest_addr(buf_a), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_c), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_c));
                Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_b), (const LibClipPos *)(uintptr_t)guest_addr(buf_b), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_c), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_c));
                Lib_VtxEmitPair((s32)guest_addr(point_c), guest_addr(buf_c));
                break;
            case 4u:
                stale_arg = guest_addr(buf_a);
                Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_c), (const LibClipPos *)(uintptr_t)guest_addr(buf_c), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_a), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_a));
                if (ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                stale_arg = guest_addr(buf_b);
                Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_c), (const LibClipPos *)(uintptr_t)guest_addr(buf_c), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_b), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_b));
                break;
            case 5u:
                stale_arg = guest_addr(buf_b);
                Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_c), (const LibClipPos *)(uintptr_t)guest_addr(buf_c), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_b), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_b));
                break;
            case 6u:
                stale_arg = guest_addr(buf_a);
                Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_c), (const LibClipPos *)(uintptr_t)guest_addr(buf_c), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_a), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_a));
                ok_at_switch = 1u;
                break;
            default:
                stale_arg = guest_addr(buf_c);
                Lib_VtxEmitTexNearCross((const LibClipPos *)(uintptr_t)guest_addr(point_a), (const LibClipPos *)(uintptr_t)guest_addr(buf_a), (const LibClipTexAttr *)(uintptr_t)guest_addr(point_c), (const LibClipTexAttr *)(uintptr_t)guest_addr(buf_c));
                if (ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                Lib_VtxEmitPair((s32)guest_addr(point_c), guest_addr(buf_c));
                break;
            }
            stage = STAGE_EMIT_DONE;
            break;

        case STAGE_EMIT_DONE:
            remaining -= 1;
            if (remaining != 0) {
                stage = STAGE_ADVANCE_NEXT;
            } else {
                write_strip_end();
                stage = STAGE_FINISH;
            }
            break;

        case STAGE_ADVANCE_NEXT:
            colour_cur += 2;
            winding ^= 1u;
            vert_cur += 8u;
            ref_local += 2;
            point_a = point_b;
            point_b = point_c;
            point_c = point_next;
            buf_tmp = buf_a;
            buf_a = buf_b;
            buf_b = buf_c;
            buf_c = buf_tmp;
            if (ok_at_switch == 0u) {
                stage = STAGE_BRANCH;
            } else {
                write_strip_end();
                if (ok != 0u) {
                    stage = STAGE_NEXT;
                } else if (window_mask == 7u) {
                    stage = STAGE_NEXT;
                } else {
                    stage = STAGE_EMIT_NEW;
                }
            }
            break;

        case STAGE_BRANCH:
            if (window_mask != 0u) {
                stage = STAGE_EMIT_NEW;
            } else {
                stage = STAGE_LAST_VERTEX;
            }
            break;

        case STAGE_NEXT:
            remaining -= 1;
            stage = STAGE_CHECK;
            break;

        case STAGE_STRIP_END:
            write_strip_end();
            stage = STAGE_FINISH;
            break;

        case STAGE_FINISH:
        default:
            g_meshScratchBase = (u8 *)(colour_cur + 2);
            return;
        }
    }
}
