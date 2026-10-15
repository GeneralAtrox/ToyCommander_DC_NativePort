#include "tc_rt.h"

/* Builds the argument block for a call. sp is the r15 at the jsr: s[i] is the word at @(4*i,r15). */
static TcArgs make_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return a;
}

s32 fn_8c056462(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* r15 after the prologue: the locals are at sp+0..sp+12 (r15 at entry is 0x8cffe000) */
    u32 sp = 0x8cffdfe8;
    u32 r4;
    u32 r5 = param_2;
    u32 r6 = param_3;
    u32 r7 = param_4;
    u32 r13;
    TcArgs args;

    wr32(sp + 0x0, param_1);
    wr32(sp + 0x4, param_2);
    wr32(sp + 0x8, param_3);
    wr32(sp + 0xc, param_4);

    args = make_args(sp, 0x3c, r5, r6, r7);
    r13 = tc_call(0x8c04f0cc, &args);
    if (r13 != 0) {
        r5 = 0x3c;
        args = make_args(sp, r13, r5, r6, r7);
        (void)tc_call(0x8c04eed8, &args);

        if (rd32(0x8c0a7788) == 2) {
            /* push param_4 onto the stack, then the call takes it as its 5th argument */
            wr32(sp - 4, rd32(sp + 0xc));
            r5 = rd32(sp);
            r6 = rd32(sp + 4);
            r7 = rd32(sp + 8);
            args = make_args(sp - 4, r13, r5, r6, r7);
            r4 = tc_call(0x8c058cbe, &args);
        } else {
            r4 = 0;
        }

        if (r4 != 0) {
            args = make_args(sp, 0x8c0a784c, r13, 2, r7);
            (void)tc_call(0x8c06e9b0, &args);
        } else {
            args = make_args(sp, r13, r5, r6, r7);
            (void)tc_call(0x8c04f102, &args);
            r13 = 0;
        }
    }

    return (s32)r13;
}
