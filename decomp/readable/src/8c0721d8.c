#include "game.h"

/* Calls a vertex function that returns a status word (0 = keep going). */
static u32 call_vertex_fn(u32 fn, u32 a4, u32 a5, u32 a6, u32 a7)
{
    return ((u32 (*)(u32, u32, u32, u32))(uintptr_t)fn)(a4, a5, a6, a7);
}

/* Calls the per-vertex light function (its result is not used). */
static void call_color_fn(u32 a4, u32 a5, u32 a6, u32 a7)
{
    ((void (*)(u32, u32, u32, u32))(uintptr_t)g_meshColorFn)(a4, a5, a6, a7);
}

static int point_behind(u32 point)
{
    const ScreenPoint *p = (const ScreenPoint *)(uintptr_t)point;
    return (s32)p->w.bits < 0;
}

/* Clip code after one more point: the flags of the last three points, newest in bit 2. */
static u32 clip_code_push(u32 code, u32 point)
{
    u32 next = code >> 1;
    if (point_behind(point)) {
        next |= 4u;
    }
    return next;
}

static u32 point_of(const u16 *rec)
{
    return (u32)(uintptr_t)(g_meshScreenPoints + rec[0]);
}

static u32 normal_of(const u16 *rec)
{
    return (u32)(uintptr_t)(g_meshNormals + rec[1]);
}

static void clear_vec3(u32 addr)
{
    Vec3 *v = (Vec3 *)(uintptr_t)addr;
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* Lights a vertex into slot (light output at +0x18), then unpacks its colour word to slot +0x0c. */
static void shade_slot(u32 slot, u32 out, u32 normal, u32 point, const u32 *rgb_src)
{
    call_color_fn(slot + 0x18u, out, normal, point);
    Color_UnpackRgb(*rgb_src, (ColorRgbF *)(uintptr_t)(slot + 0x0cu));
}

/* Ends the current strip: the end marker goes to the vertex just written. The TA write
 * pointer is read here, since the callees advance r14. */
static void end_strip_vertex(void)
{
    *(u32 *)(uintptr_t)(sh4_r(14) - 0x40u) = PVR_PCW_VERTEX_END;
}

/* Writes one polygon strip into the TA: vertices are shaded into three rotating slots and the
 * clip codes of the last three points choose the vertex functions and the strip pieces.
 * param_1 = vertex records (point index, normal index), param_2 = light output cursor,
 * param_3 = vertex count. */
void fn_8c0721d8(u32 param_1, u32 param_2, u32 param_3)
{
    enum {
        STEP_LOOP_TEST,
        STEP_ADVANCE,
        STEP_FIRST_HALF,
        STEP_SECOND_HALF,
        STEP_EDGE,
        STEP_EDGE_0,
        STEP_EDGE_1,
        STEP_EDGE_2,
        STEP_FRONT,
        STEP_MID,
        STEP_TAIL,
        STEP_SWITCH,
        STEP_CLOSE,
        STEP_END_ADVANCE,
        STEP_END,
        STEP_NEXT,
        STEP_EXIT
    };
    u32 slots[0x1c];
    const u32 slot_base = (u32)(uintptr_t)slots;
    const u16 *rec = (const u16 *)(uintptr_t)param_1;
    u32 *scratch = (u32 *)(g_meshScratchBase + 4);
    u32 normal_out = param_2 + 8u;
    s32 remaining = (s32)param_3 - 2;
    u32 parity = 1u;
    u32 skip = 0u;
    u32 clip = 0u;
    u32 fourth_arg = 0u;
    u32 tail_ok = 0u;
    u32 tail_code = 0u;
    u32 ends_strip = 0u;
    u32 point_older = 0u;
    u32 point_prev = 0u;
    u32 point_cur = 0u;
    u32 point_next = 0u;
    u32 slot_a = slot_base;
    u32 slot_b = slot_base + 0x20u;
    u32 slot_c = slot_base + 0x40u;
    int step = STEP_LOOP_TEST;

    clear_vec3(slot_a);
    clear_vec3(slot_b);
    clear_vec3(slot_c);

    point_prev = point_of(rec);
    clip = point_behind(point_prev) ? 4u : 0u;
    rec += 2;
    point_cur = point_of(rec);
    clip = clip_code_push(clip, point_cur);

    for (;;) {
        switch (step) {
        case STEP_LOOP_TEST:
            if (remaining > 0) {
                step = STEP_ADVANCE;
            } else {
                step = STEP_EXIT;
            }
            break;

        case STEP_ADVANCE:
            scratch += 1;
            parity ^= 1u;
            normal_out += 8u;
            rec += 2;
            point_older = point_prev;
            point_prev = point_cur;
            point_cur = point_of(rec);
            {
                u32 swap = slot_a;
                slot_a = slot_b;
                slot_b = swap;
            }
            skip >>= 1;
            clip = clip_code_push(clip, point_cur);
            if (clip == 7u) {
                step = STEP_NEXT;
            } else {
                fourth_arg = point_cur;
                if (call_vertex_fn(g_meshVertexFns[clip != 0u ? 2 : 0], parity, point_older, point_prev, point_cur) == 0u) {
                    step = STEP_FIRST_HALF;
                } else {
                    step = STEP_NEXT;
                }
            }
            break;

        case STEP_FIRST_HALF:
            if ((skip & 1u) == 0u) {
                shade_slot(slot_a, normal_out - 0x10u, normal_of(rec - 4), fourth_arg, scratch - 2);
            }
            step = STEP_SECOND_HALF;
            break;

        case STEP_SECOND_HALF:
            if ((skip & 2u) == 0u) {
                shade_slot(slot_b, normal_out - 8u, normal_of(rec - 2), fourth_arg, scratch - 1);
            }
            step = STEP_EDGE;
            break;

        case STEP_EDGE:
            skip = 3u;
            switch (clip & 3u) {
            case 0u:
                step = STEP_EDGE_0;
                break;
            case 1u:
                step = STEP_EDGE_1;
                break;
            case 2u:
                step = STEP_EDGE_2;
                break;
            default:
                step = STEP_TAIL;
                break;
            }
            break;

        case STEP_EDGE_0:
            fn_8c0757c8((s32)point_older, slot_a);
            fn_8c0757c8((s32)point_prev, slot_b);
            if (clip != 0u) {
                step = STEP_TAIL;
            } else {
                step = STEP_FRONT;
            }
            break;

        case STEP_EDGE_1:
            fourth_arg = slot_b;
            fn_8c072148(point_older, point_prev, slot_b, slot_a);
            fn_8c0757c8((s32)point_prev, slot_b);
            step = STEP_TAIL;
            break;

        case STEP_EDGE_2:
            fn_8c0757c8((s32)point_older, slot_a);
            fourth_arg = slot_a;
            fn_8c072148(point_prev, point_older, slot_a, slot_b);
            step = STEP_TAIL;
            break;

        case STEP_FRONT:
            shade_slot(slot_a, normal_out, normal_of(rec), fourth_arg, scratch);
            fn_8c0757c8((s32)point_cur, slot_a);
            remaining -= 1;
            if (remaining == 0) {
                step = STEP_END;
            } else {
                step = STEP_MID;
            }
            break;

        case STEP_MID:
            scratch += 1;
            parity ^= 1u;
            normal_out += 8u;
            rec += 2;
            point_older = point_prev;
            point_prev = point_cur;
            point_cur = point_of(rec);
            {
                u32 swap = slot_a;
                slot_a = slot_b;
                slot_b = swap;
            }
            clip = clip_code_push(clip, point_cur);
            fourth_arg = point_cur;
            if (call_vertex_fn(g_meshVertexFns[clip != 0u ? 2 : 0], parity, point_older, point_prev, point_cur) == 0u) {
                if (clip != 0u) {
                    step = STEP_TAIL;
                } else {
                    step = STEP_FRONT;
                }
            } else {
                end_strip_vertex();
                step = STEP_NEXT;
            }
            break;

        case STEP_TAIL:
            tail_ok = 1u;
            tail_code = clip;
            shade_slot(slot_c, normal_out, normal_of(rec), fourth_arg, scratch);
            if (remaining != 1) {
                point_next = point_of(rec + 2);
                clip = clip_code_push(clip, point_next);
                if (clip != 7u) {
                    fourth_arg = point_next;
                    if (call_vertex_fn(g_meshVertexFns[clip != 0u ? 2 : 0], parity ^ 1u, point_prev, point_cur, point_next) == 0u) {
                        tail_ok = 0u;
                    }
                }
            }
            step = STEP_SWITCH;
            break;

        case STEP_SWITCH:
            ends_strip = tail_ok;
            switch (tail_code) {
            case 2u:
                fn_8c0757c8((s32)point_cur, slot_c);
                fn_8c072148(point_prev, point_cur, slot_c, slot_b);
                fourth_arg = slot_c;
                if (tail_ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                break;
            case 3u:
                fn_8c072148(point_older, point_cur, slot_c, slot_a);
                fn_8c072148(point_prev, point_cur, slot_c, slot_b);
                fn_8c0757c8((s32)point_cur, slot_c);
                fourth_arg = slot_c;
                break;
            case 4u:
                fn_8c072148(point_cur, point_older, slot_a, slot_c);
                fourth_arg = slot_a;
                if (tail_ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                fn_8c072148(point_cur, point_prev, slot_b, slot_c);
                fourth_arg = slot_b;
                break;
            case 5u:
                fn_8c072148(point_cur, point_prev, slot_b, slot_c);
                fourth_arg = slot_b;
                break;
            case 6u:
                fn_8c072148(point_cur, point_older, slot_a, slot_c);
                fourth_arg = slot_a;
                ends_strip = 1u;
                break;
            default:
                fn_8c072148(point_older, point_cur, slot_c, slot_a);
                fourth_arg = slot_c;
                if (tail_ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                fn_8c0757c8((s32)point_cur, slot_c);
                break;
            }
            step = STEP_CLOSE;
            break;

        case STEP_CLOSE:
            remaining -= 1;
            if (remaining == 0) {
                step = STEP_END;
            } else {
                step = STEP_END_ADVANCE;
            }
            break;

        case STEP_END_ADVANCE:
            scratch += 1;
            parity ^= 1u;
            normal_out += 8u;
            rec += 2;
            point_older = point_prev;
            point_prev = point_cur;
            point_cur = point_next;
            {
                u32 rotate = slot_a;
                slot_a = slot_b;
                slot_b = slot_c;
                slot_c = rotate;
            }
            if (ends_strip == 0u) {
                if (clip != 0u) {
                    step = STEP_TAIL;
                } else {
                    step = STEP_FRONT;
                }
            } else {
                end_strip_vertex();
                if (tail_ok != 0u || clip == 7u) {
                    step = STEP_NEXT;
                } else {
                    step = STEP_TAIL;
                }
            }
            break;

        case STEP_END:
            end_strip_vertex();
            step = STEP_EXIT;
            break;

        case STEP_NEXT:
            remaining -= 1;
            step = STEP_LOOP_TEST;
            break;

        case STEP_EXIT:
            g_meshScratchBase = (u8 *)(scratch + 1);
            return;
        }
    }
}
