#include "game.h"

/* One vertex's working slot (0x20 bytes): its position, its colour, and the light output at +0x18. */
typedef struct StripSlot {
    Vec3 pos;                /* 0x00: cleared at the start of the strip */
    ColorRgbF color;         /* 0x0c: unpacked from the vertex colour word */
    u8 unknown_18[0x8];      /* 0x18: the light output (ColorRgbF[2]) starts here and runs into the next slot */
} StripSlot;

/* This function's frame: the three slots start at 0x38. */
typedef struct StripFrame {
    u8 unknown_00[0x38];
    StripSlot slots[3];
} StripFrame;

/* Calls a vertex function that returns a status word (0 = keep going). */
static u32 call_vertex_fn(u32 fn, u32 a4, u32 a5, u32 a6, u32 a7)
{
    return ((u32 (*)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32))(uintptr_t)fn)(
        a4, a5, a6, a7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

/* Calls the per-vertex light function (its result is not used). */
static void call_color_fn(ColorRgbF *light, u32 a5, u32 a6, u32 a7)
{
    ((void (*)(ColorRgbF *, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32))(uintptr_t)g_meshColorFn)(
        light, a5, a6, a7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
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

static u32 addr_of(const void *p)
{
    return (u32)(uintptr_t)p;
}

static void clear_slot_pos(StripSlot *slot)
{
    slot->pos.x = 0.0f;
    slot->pos.y = 0.0f;
    slot->pos.z = 0.0f;
}

/* Lights a vertex (its light output is at the slot's +0x18), then unpacks its colour word into the slot. */
static void shade_slot(StripSlot *slot, u32 out, u32 normal, u32 point, const u32 *rgb_src)
{
    call_color_fn((ColorRgbF *)(void *)((u8 *)slot + 0x18), out, normal, point);
    Color_UnpackRgb(*rgb_src, &slot->color);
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
void Mesh_EmitStrip3(u32 vertexRecs, u32 lightOut, u32 vertexCount)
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
    StripFrame frame;
    StripSlot *slot_a = &frame.slots[0];
    StripSlot *slot_b = &frame.slots[1];
    StripSlot *slot_c = &frame.slots[2];
    const u16 *rec = (const u16 *)(uintptr_t)vertexRecs;
    u32 *scratch = (u32 *)(g_meshScratchBase + 4);
    u32 normal_out = lightOut + 8u;
    s32 remaining = (s32)vertexCount - 2;
    u32 parity = 1u;
    u32 skip = 0u;
    u32 clip = 0u;
    u32 arg_point = 0u;
    u32 tail_ok = 0u;
    u32 tail_code = 0u;
    u32 ends_strip = 0u;
    u32 point_older = 0u;
    u32 point_prev = 0u;
    u32 point_cur = 0u;
    u32 point_next = 0u;
    int step = STEP_LOOP_TEST;

    clear_slot_pos(slot_a);
    clear_slot_pos(slot_b);
    clear_slot_pos(slot_c);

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
                StripSlot *swap_slot = slot_a;
                slot_a = slot_b;
                slot_b = swap_slot;
            }
            skip >>= 1;
            clip = clip_code_push(clip, point_cur);
            if (clip == 7u) {
                step = STEP_NEXT;
            } else {
                arg_point = point_cur;
                if (call_vertex_fn(g_meshVertexFns[clip != 0u ? 2 : 0], parity, point_older, point_prev, point_cur) == 0u) {
                    step = STEP_FIRST_HALF;
                } else {
                    step = STEP_NEXT;
                }
            }
            break;

        case STEP_FIRST_HALF:
            if ((skip & 1u) == 0u) {
                shade_slot(slot_a, normal_out - 0x10u, normal_of(rec - 4), arg_point, scratch - 2);
            }
            step = STEP_SECOND_HALF;
            break;

        case STEP_SECOND_HALF:
            if ((skip & 2u) == 0u) {
                shade_slot(slot_b, normal_out - 8u, normal_of(rec - 2), arg_point, scratch - 1);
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
            Lib_VtxEmitPair((s32)point_older, addr_of(slot_a));
            Lib_VtxEmitPair((s32)point_prev, addr_of(slot_b));
            if (clip != 0u) {
                step = STEP_TAIL;
            } else {
                step = STEP_FRONT;
            }
            break;

        case STEP_EDGE_1:
            arg_point = addr_of(slot_b);
            Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_older, (const LibClipPos *)(uintptr_t)addr_of(slot_a), (const LibClipTexAttr *)(uintptr_t)point_prev, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_b));
            Lib_VtxEmitPair((s32)point_prev, addr_of(slot_b));
            step = STEP_TAIL;
            break;

        case STEP_EDGE_2:
            Lib_VtxEmitPair((s32)point_older, addr_of(slot_a));
            arg_point = addr_of(slot_a);
            Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_prev, (const LibClipPos *)(uintptr_t)addr_of(slot_b), (const LibClipTexAttr *)(uintptr_t)point_older, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_a));
            step = STEP_TAIL;
            break;

        case STEP_FRONT:
            shade_slot(slot_a, normal_out, normal_of(rec), arg_point, scratch);
            Lib_VtxEmitPair((s32)point_cur, addr_of(slot_a));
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
                StripSlot *swap_slot = slot_a;
                slot_a = slot_b;
                slot_b = swap_slot;
            }
            clip = clip_code_push(clip, point_cur);
            arg_point = point_cur;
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
            shade_slot(slot_c, normal_out, normal_of(rec), arg_point, scratch);
            if (remaining != 1) {
                point_next = point_of(rec + 2);
                clip = clip_code_push(clip, point_next);
                if (clip != 7u) {
                    arg_point = point_next;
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
                Lib_VtxEmitPair((s32)point_cur, addr_of(slot_c));
                Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_prev, (const LibClipPos *)(uintptr_t)addr_of(slot_b), (const LibClipTexAttr *)(uintptr_t)point_cur, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_c));
                arg_point = addr_of(slot_c);
                if (tail_ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                break;
            case 3u:
                Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_older, (const LibClipPos *)(uintptr_t)addr_of(slot_a), (const LibClipTexAttr *)(uintptr_t)point_cur, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_c));
                Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_prev, (const LibClipPos *)(uintptr_t)addr_of(slot_b), (const LibClipTexAttr *)(uintptr_t)point_cur, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_c));
                Lib_VtxEmitPair((s32)point_cur, addr_of(slot_c));
                arg_point = addr_of(slot_c);
                break;
            case 4u:
                Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_cur, (const LibClipPos *)(uintptr_t)addr_of(slot_c), (const LibClipTexAttr *)(uintptr_t)point_older, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_a));
                arg_point = addr_of(slot_a);
                if (tail_ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_cur, (const LibClipPos *)(uintptr_t)addr_of(slot_c), (const LibClipTexAttr *)(uintptr_t)point_prev, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_b));
                arg_point = addr_of(slot_b);
                break;
            case 5u:
                Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_cur, (const LibClipPos *)(uintptr_t)addr_of(slot_c), (const LibClipTexAttr *)(uintptr_t)point_prev, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_b));
                arg_point = addr_of(slot_b);
                break;
            case 6u:
                Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_cur, (const LibClipPos *)(uintptr_t)addr_of(slot_c), (const LibClipTexAttr *)(uintptr_t)point_older, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_a));
                arg_point = addr_of(slot_a);
                ends_strip = 1u;
                break;
            default:
                Lib_VtxEmitNearTex((const LibClipPos *)(uintptr_t)point_older, (const LibClipPos *)(uintptr_t)addr_of(slot_a), (const LibClipTexAttr *)(uintptr_t)point_cur, (const LibClipTexAttr *)(uintptr_t)addr_of(slot_c));
                arg_point = addr_of(slot_c);
                if (tail_ok == 0u) {
                    Lib_VtxRepeatPrevTex();
                }
                Lib_VtxEmitPair((s32)point_cur, addr_of(slot_c));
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
                StripSlot *rotate_slot = slot_a;
                slot_a = slot_b;
                slot_b = slot_c;
                slot_c = rotate_slot;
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
