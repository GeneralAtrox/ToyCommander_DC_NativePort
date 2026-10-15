#include "tc_rt.h"

static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.u = bits;
    return v.f;
}

void fn_8c028602(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    TcArgs args;
    /* r15 after sts.l PR,@-r15 and add #-0x20,r15; the stack base is not exposed by tc_rt.h */
    u32 frame = 0x8cffdfdcu;
    /* r15 at the jsr, after mov.l r3,@-r15 */
    u32 sp = frame - 4u;

    args.r[0] = frame + 0x10u;  /* r4: sp + 0x14 after the delay slot */
    args.r[1] = sp + 0xcu;      /* r5 */
    args.r[2] = param_6;        /* r6 = [frame] */
    args.r[3] = param_7;        /* r7 = [frame+4] */

    args.fr[0] = bits_to_f32(param_1);
    args.fr[1] = bits_to_f32(param_2);
    args.fr[2] = bits_to_f32(param_3);
    args.fr[3] = bits_to_f32(param_4);
    args.fr[4] = bits_to_f32(param_5);
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    args.s[0] = 0xf0000000u;    /* @(0,r15) */
    args.s[1] = param_6;
    args.s[2] = param_7;
    args.s[3] = param_4;
    args.s[4] = param_5;
    args.s[5] = 0u;
    args.s[6] = param_1;
    args.s[7] = param_2;

    tc_call(0x8c0583a6u, &args);
}
