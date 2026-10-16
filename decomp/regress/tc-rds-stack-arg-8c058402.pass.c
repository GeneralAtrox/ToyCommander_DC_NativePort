#include "game.h"

/* Builds the clip record at the TA write pointer (r14: a PVR list header, four corners, a user-clip word) and pushes
 * the clip rectangle after it. y1 is the fifth argument: SHC passes it on the stack, and raw.c reads it as
 * rd32(0x8cffe000) (stack argument 0), which Haiku took for an unnamed global (TC 8c058402, batch 22: raw.c's
 * stack addresses annotated, context.md's stack section, RR6). */
void Pvr_EmitListClip(u32 pcw, s32 x0, s32 y0, s32 x1, s32 y1)
{
    struct ClipFrame {
        u32 pcw;            /* 0x00 */
        u32 zero[3];        /* 0x04 */
        u8 unknown_10[0x10];
        u32 vertex_pcw;     /* 0x20 */
        f32 corners[4][3];  /* 0x24: corner 3's z is not written */
        u8 unknown_54[0x4c];
        u32 clip_pcw;       /* 0xa0 */
        u8 unknown_a4[0xc];
        s32 arg_x0;         /* 0xb0 */
        s32 arg_y0;         /* 0xb4 */
        s32 arg_x1;         /* 0xb8 */
        u32 arg_y1;         /* 0xbc */
    };
    u32 sp = sh4_r(14);
    struct ClipFrame *frame = (struct ClipFrame *)(uintptr_t)sp;

    frame->pcw = pcw;
    frame->zero[0] = 0;
    frame->zero[1] = 0;
    frame->zero[2] = 0;
    frame->vertex_pcw = 0xf0000000u;
    frame->corners[0][0] = -1.5f;
    frame->corners[0][1] = -1.0f;
    frame->corners[0][2] = 0.099999994f;
    frame->corners[1][0] = -0.5f;
    frame->corners[1][1] = -1.0f;
    frame->corners[1][2] = 0.099999994f;
    frame->corners[2][0] = -0.5f;
    frame->corners[2][1] = -0.5f;
    frame->corners[2][2] = 0.099999994f;
    frame->corners[3][0] = -1.5f;
    frame->corners[3][1] = -0.5f;
    frame->clip_pcw = 0x20000000u;
    sh4_set_r(14, sp + 0xc0u);
    frame->arg_x0 = x0;
    frame->arg_y0 = y0;
    frame->arg_x1 = x1;
    frame->arg_y1 = (u32)y1;
}
