#include "tc_rt.h"

/* Calls a callee that takes integer arguments in r4..r6 only. */
static u32 call_int(u32 target, u32 a0, u32 a1, u32 a2)
{
    TcArgs args;
    u32 i;

    args.r[0] = a0;
    args.r[1] = a1;
    args.r[2] = a2;
    args.r[3] = 0;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }
    return tc_call(target, &args);
}

s32 fn_8c09c524(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    const u32 frame = 0x8cffdfe8u; /* r15 after the prologue (entry r15 - 24) */
    u32 r14 = (u32)param_1;
    u32 r11 = (u32)param_3;
    u32 r12 = (u32)param_4;
    u32 t;
    u16 v;

    wr32(frame, (u32)param_2);

    if (r14 == 0) {
        r14 = call_int(0x8c04c18cu, 1u, 0x1114u, 0u);
    }
    if (r14 == 0) {
        return 0;
    }

    if (rd32(frame) != 0) {
        wr32(r14 + 0x1044u, rd32(frame));
        t = call_int(0x8c09b3feu, r14, 0, 0);
        if (t != 0) {
            t = call_int(0x8c09c114u, r14, 0, 0);
            if (t != 0) {
                call_int(0x8c04c1beu, r14, 0, 0);
                return 0;
            }
            t = call_int(0x8c09b3feu, r14, 0, 0);
            if (t != 0) {
                call_int(0x8c04c1beu, r14, 0, 0);
                return 0;
            }
        }

        /* LAB_8c09c586 */
        if ((s32)r12 < 1) {
            v = rd16(r14 + 0x16u);
            r12 = (u32)(s32)(s16)v;
            wr16(r14 + 0x0eu, v);
        }
        if ((s32)r11 < 1) {
            v = rd16(r14 + 0x14u);
            r11 = (u32)(s32)(s16)v;
            wr16(r14 + 0x0cu, v);
        }
    }

    /* LAB_8c09c59c */
    t = call_int(0x8c09c416u, r14, r11, r12);
    if (t != 0) {
        /* LAB_8c09c5b0 */
        wr32(r14 + 0x34u, 0x8c09c38cu);
        wr32(r14 + 0x2cu, 0x8c09c4e4u);
        wr32(r14 + 0x24u, 0x8c09c4c6u);
        wr32(r14 + 0x28u, 0x8c09c524u);
        wr32(r14 + 0x4cu, 0x8c09c336u);
        wr32(r14 + 0x3cu, 0x8c09c508u);
        wr32(r14 + 0x1094u, 4u);
        wr32(r14 + 0x1090u, 4u);
        return (s32)r14;
    }

    /* LAB_8c09c5a8 */
    call_int(0x8c04c1beu, r14, 0, 0);
    return 0;
}
