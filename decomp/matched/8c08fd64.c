#include "tc_rt.h"

/* Bit copy from a 32-bit guest/register value to an f32 argument slot (no arithmetic). */
static f32 bits_f32(u32 v)
{
    union {
        u32 u;
        f32 f;
    } cv;
    cv.u = v;
    return cv.f;
}

/* jsr 0x8c058360 with r4 = frame+0x60, r5, r6 as given, fr4..fr11 and stack words as the original has them. */
static void call_cb(u32 frame, u32 a5, u32 a6, u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6, u32 p7, u32 p8)
{
    TcArgs a;
    u32 i;

    a.r[0] = frame + 0x60u;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = 0u;
    a.fr[0] = bits_f32(p1);
    a.fr[1] = bits_f32(p2);
    a.fr[2] = bits_f32(p3);
    a.fr[3] = bits_f32(p4);
    a.fr[4] = bits_f32(p5);
    a.fr[5] = bits_f32(p6);
    a.fr[6] = bits_f32(p7);
    a.fr[7] = bits_f32(p8);
    for (i = 0; i < 8u; i++) {
        a.s[i] = rd32(frame + 4u * i);
    }
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c058360u, &a);
}

void fn_8c08fd64(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_s0, u32 param_s1, u32 param_s2, u32 param_s3)
{
    u32 sp = 0x8cffe000u;      /* r15 at entry */
    u32 frame = sp - 0x84u;    /* r15 after the prologue */
    u32 g;                     /* fr3 = global 0x8c0a77a0 (bits) */

    (void)param_s0;
    (void)param_s1;
    (void)param_s2;
    (void)param_s3;

    /* prologue: mov.l r13,@-r15 / r12 / r11 / r10, sts.l PR,@-r15 */
    wr32(sp - 4u, sh4_r(13));
    wr32(sp - 8u, sh4_r(12));
    wr32(sp - 12u, sh4_r(11));
    wr32(sp - 16u, sh4_r(10));
    wr32(sp - 20u, 0u);        /* PR at entry: not accessible through the runtime API */

    g = rd32(0x8c0a77a0u);

    /* block 1 */
    wr32(frame + 0x54u, param_3);
    wr32(frame + 0x58u, param_4);
    wr32(frame + 0x4cu, param_5);
    wr32(frame + 0x48u, param_6);
    wr32(frame + 0x5cu, param_7);
    wr32(frame + 0x50u, param_8);
    wr32(frame + 0x44u, g);
    wr32(frame + 0x40u, param_2);
    wr32(frame + 0x3cu, param_1);
    wr32(frame + 0x60u, 0u);
    wr32(frame + 0x64u, param_1);
    wr32(frame + 0x68u, param_2);
    wr32(frame + 0x6cu, g);
    call_cb(frame, param_9, 0xe0000000u, param_1, param_2, param_3, param_4, param_5, param_6, param_7, param_8);

    /* block 2 */
    wr32(frame + 0x30u, g);
    wr32(frame + 0x24u, param_4);
    wr32(frame + 0x38u, param_3);
    wr32(frame + 0x60u, 0u);
    wr32(frame + 0x64u, param_3);
    wr32(frame + 0x68u, param_4);
    wr32(frame + 0x6cu, g);
    call_cb(frame, param_9, 0xe0000000u, param_1, param_2, param_3, param_4, param_5, param_6, param_7, param_8);

    /* block 3 */
    wr32(frame + 0x20u, g);
    wr32(frame + 0x28u, param_6);
    wr32(frame + 0x2cu, param_5);
    wr32(frame + 0x60u, 0u);
    wr32(frame + 0x64u, param_5);
    wr32(frame + 0x68u, param_6);
    wr32(frame + 0x6cu, g);
    call_cb(frame, param_9, 0xe0000000u, param_1, param_2, param_3, param_4, param_5, param_6, param_7, param_8);

    /* block 4 */
    wr32(frame + 0x34u, g);
    wr32(frame + 0x00u, param_8);
    wr32(frame + 0x10u, param_7);
    wr32(frame + 0x60u, 0u);
    wr32(frame + 0x64u, param_7);
    wr32(frame + 0x68u, param_8);
    wr32(frame + 0x6cu, g);
    call_cb(frame, param_9, 0xe0000000u, param_1, param_2, param_3, param_4, param_5, param_6, param_7, param_8);

    /* block 5 */
    {
        u32 s0 = rd32(sp + 0u);
        u32 s1 = rd32(sp + 4u);
        wr32(frame + 0x04u, g);
        wr32(frame + 0x08u, s1);
        wr32(frame + 0x0cu, s0);
        wr32(frame + 0x60u, 0u);
        wr32(frame + 0x64u, s0);
        wr32(frame + 0x68u, s1);
        wr32(frame + 0x6cu, g);
        call_cb(frame, param_9, 0xe0000000u, param_1, param_2, param_3, param_4, param_5, param_6, param_7, param_8);
    }

    /* block 6 */
    {
        u32 s2 = rd32(sp + 8u);
        u32 s3 = rd32(sp + 12u);
        wr32(frame + 0x1cu, g);
        wr32(frame + 0x18u, s3);
        wr32(frame + 0x14u, s2);
        wr32(frame + 0x60u, 0u);
        wr32(frame + 0x64u, s2);
        wr32(frame + 0x68u, s3);
        wr32(frame + 0x6cu, g);
        call_cb(frame, param_9, 0xf0000000u, param_1, param_2, param_3, param_4, param_5, param_6, param_7, param_8);
    }
}
