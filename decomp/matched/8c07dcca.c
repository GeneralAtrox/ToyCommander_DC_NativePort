#include "tc_rt.h"

/* bsr 0x8c07d788: four integer arguments in r4..r7; stack words are the frame at r15. */
static u32 call_d788(u32 sp, u32 a, u32 b, u32 c, u32 d)
{
    TcArgs args = { 0 };
    args.r[0] = a;
    args.r[1] = b;
    args.r[2] = c;
    args.r[3] = d;
    args.s[0] = rd32(sp);
    args.s[1] = rd32(sp + 4u);
    args.s[2] = rd32(sp + 8u);
    args.s[3] = rd32(sp + 12u);
    args.s[4] = rd32(sp + 16u);
    args.s[5] = rd32(sp + 20u);
    args.s[6] = rd32(sp + 24u);
    args.s[7] = rd32(sp + 28u);
    return tc_call(0x8c07d788u, &args);
}

u32 fn_8c07dcca(s32 param_1, s32 param_2, u32 param_3, u32 param_4)
{
    u32 sp = 0x8cffdfd4u;
    u32 r12 = (u32)param_1;
    u32 r13 = (u32)param_2;
    u32 r11 = 0x8c0ad71cu;
    u32 r10 = 12u;
    u32 r8;
    u32 r9;
    u32 r5;
    u32 lc;
    u32 c1;
    u32 c2;

    wr32(sp, param_3);
    wr32(sp + 4u, param_4);

    for (;;) {
        r8 = (u32)(s32)(s8)rd8(r11);
        r9 = r8;
        lc = (u32)(s32)(s8)rd8(r11 + 1u);
        wr32(sp + 12u, lc);
        r5 = rd32(sp + 12u);
        r5 = (r5 << 1) + r5;
        r9 = (r9 << 1) + r8;
        r5 = r5 << 2;
        r9 = r9 << 2;
        wr32(sp + 8u, r5);
        c1 = call_d788(sp, r9 + r12, r5 + r12, r13, rd32(sp + 4u));
        if (c1 != 0u) {
            return 1u;
        }
        r5 = rd32(sp + 8u);
        c2 = call_d788(sp, r9 + r13, r5 + r13, r12, rd32(sp));
        if (c2 != 0u) {
            return 1u;
        }
        r10 = r10 - 1u;
        r11 = r11 + 2u;
        if ((s32)r10 <= 0) {
            break;
        }
    }
    return 0u;
}
