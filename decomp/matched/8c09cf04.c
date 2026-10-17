#include "tc_rt.h"

void fn_8c09cf04(s32 param_1, s32 param_2)
{
    u32 p;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r14;
    u32 X;
    u32 H;
    u32 c;
    u32 off;
    u32 y;
    s32 w;
    TcArgs args = {0};

    p = (u32)param_1;
    r6 = (u32)param_2;
    r13 = sh4_r(13);
    r14 = sh4_r(14);

    r7 = rd32(p + 4u);
    r5 = (u32)rd8(r7 + 2u);
    w = (s32)(s16)rd16(r7);
    r3 = rd32(p + 8u);
    if ((w & 1) != 0) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }

    r0 = 0u;
    for (;;) {
        r1 = r0 & 0xffu;
        w = (s32)(s16)rd16(r7 + 8u);
        r7 = r7 + 8u;
        r5 = r5 + r1;
        r2 = rd32(r3 + (u32)(w >> 1));
        if ((w & 1) != 0) {
            break;
        }
        r0 = (u32)rd8(r7 + 2u);
        if (r2 != r6) {
            break;
        }
    }

    wr32(p + 4u, r7);
    wr32(p + 0x10u, r2);
    r5 = r5 << 3;
    c = rd32(p + 0xcu);
    r14 = r14 + r5;
    r1 = r14 - 4u;
    r2 = rd32(r1);
    r13 = r13 + r5;

    /* shared tail */
    X = r2;
    r12 = X;
    off = (0u - c) << 2;
    H = X >> 16;
    y = rd32(r1 + off);
    r12 = r12 & 0x00ff00ffu;
    r3 = y & 0x00ff00ffu;
    r11 = H;
    r12 = r12 - r3;
    r6 = 0x00ff00ffu >> 8;
    r1 = y >> 16;
    r11 = r11 & r6;
    r1 = r1 & r6;
    r6 = rd32(p + 0x10u);
    r11 = r11 - r1;
    r3 = r11 << 16;
    r11 = r11 + r3;

    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    args.r[0] = p;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(r6, &args);
}
