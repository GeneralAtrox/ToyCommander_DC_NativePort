#include "tc_rt.h"

/* Call to 0x8c07963c: r4..r7 as given, s0 = word pushed at @(0,r15) before the call. */
static u32 call_07963c(u32 r4, u32 r5, u32 r6, u32 r7, u32 s0)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = s0;
    return tc_call(0x8c07963cu, &args);
}

void fn_8c079c1e(u32 param_1, u32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_11, u32 param_12, u32 param_13, u32 param_14)
{
    /* sp = r15 after the prologue (entry 0x8cffe000, 7 pushes, sub #0x1c). */
    u32 sp = 0x8cffe000u - 56u;
    u32 a = param_1;
    u32 b = param_2;
    u32 c = (u32)param_3;
    u32 d = (u32)param_4;
    u32 r8;
    u32 r12;
    u32 r13;
    u32 r8b;
    u32 r3;
    u32 obj;
    u32 R;
    u32 t20;
    u32 t10;
    u32 t08;

    r13 = (u32)param_5;
    r12 = (u32)param_6;
    r8 = param_7;

    wr32(sp, b);

    if ((r8 & 0x30u) == 0) {
        sp -= 4u;
        wr32(sp, r12);
        R = call_07963c(a, c + r12, d, r13 - (r12 << 1), r12);
    } else {
        r3 = r12 - (r13 << 1);
        sp -= 4u;
        wr32(sp, r3);
        R = call_07963c(a, c, d + r13, r13, r3);
    }
    sp += 4u;

    obj = R;
    wr32(obj + 0x1cu, b);
    wr32(obj + 0x14u, (0x00120200u | param_7) & 0xfbffffffu);
    wr32(obj + 0x20u, param_8);
    wr32(obj + 0x10u, 0x800u);
    wr32(obj + 0x28u, param_9);
    wr32(obj + 0x2cu, param_10);
    wr32(obj + 0x38u, param_13);
    wr32(obj + 0x40u, param_13);
    wr32(obj + 0x3cu, param_14);
    wr32(obj + 0x44u, param_14);

    r8 = param_7 & 0x7fcfffffu;
    t20 = r8 & 0x20u;
    t10 = r8 & 0x10u;
    t08 = r8 & 0x8u;
    wr32(sp + 0x8u, t20);
    wr32(sp + 0x10u, d - r13 + r12);
    wr32(sp + 0x4u, t10);
    wr32(sp + 0xcu, t08);
    wr32(sp + 0x14u, c + r13 - r12);

    if (t20 != 0) {
        sp -= 4u;
        wr32(sp, r13);
        R = call_07963c(a, c, d - r13 + r12, r13, r13);
    } else if (t10 != 0) {
        sp -= 4u;
        wr32(sp, r13);
        R = call_07963c(a, c, d, r13, r13);
    } else if (t08 == 0) {
        sp -= 4u;
        wr32(sp, r12);
        R = call_07963c(a, c, d, r12, r12);
    } else {
        sp -= 4u;
        wr32(sp, r12);
        R = call_07963c(a, c + r13 - r12, d, r12, r12);
    }
    sp += 4u;

    obj = R;
    wr32(obj + 0x1cu, b);
    r8 = r8 | 0x24000240u;
    r8b = r8;
    wr32(sp + 0x18u, r8b);
    wr32(obj + 0x14u, r8b);
    if ((r8b & 0x04000000u) != 0) {
        wr32(obj + 0x14u, r8b | 0x00800000u);
    }
    wr32(obj + 0x20u, 0x8c0a27b0u);
    wr32(obj + 0x10u, 0x20u);
    wr32(obj + 0x28u, param_9);
    wr32(obj + 0x2cu, param_11);
    wrf32(obj + 0x34u, 2048.0f);
    wr32(obj + 0x38u, param_13);
    wr32(obj + 0x40u, param_13);
    wr32(obj + 0x3cu, param_14);
    wr32(obj + 0x44u, param_14);

    if (t20 != 0) {
        sp -= 4u;
        wr32(sp, r13);
        R = call_07963c(a, c, d, r13, r13);
    } else if (t10 != 0) {
        sp -= 4u;
        wr32(sp, r13);
        R = call_07963c(a, c, d - r13 + r12, r13, r13);
    } else if (t08 == 0) {
        sp -= 4u;
        wr32(sp, r12);
        R = call_07963c(a, c + r13 - r12, d, r12, r12);
    } else {
        sp -= 4u;
        wr32(sp, r12);
        R = call_07963c(a, c, d, r12, r12);
    }
    sp += 4u;

    obj = R;
    wr32(obj + 0x1cu, b);
    wr32(obj + 0x14u, r8b);
    if ((r8b & 0x04000000u) != 0) {
        wr32(obj + 0x14u, r8b | 0x00800000u);
    }
    wr32(obj + 0x14u, rd32(obj + 0x14u) & 0xffffffc3u);
    if (t20 != 0) {
        wr32(obj + 0x14u, rd32(obj + 0x14u) | 0x10u);
    } else if (t10 != 0) {
        wr32(obj + 0x14u, rd32(obj + 0x14u) | 0x20u);
    } else if (t08 == 0) {
        wr32(obj + 0x14u, rd32(obj + 0x14u) | 0x8u);
    }

    wr32(obj + 0x20u, 0x8c0a27b4u);
    wr32(obj + 0x10u, 0x40u);
    wr32(obj + 0x28u, param_9);
    wr32(obj + 0x2cu, param_12);
    wrf32(obj + 0x34u, 2048.0f);
    wr32(obj + 0x38u, param_13);
    wr32(obj + 0x40u, param_13);
    wr32(obj + 0x3cu, param_14);
    wr32(obj + 0x44u, param_14);

    (void)r3;
}
