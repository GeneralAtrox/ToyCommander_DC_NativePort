#include "tc_rt.h"

void fn_8c09f2ac(s32 param_1, u32 param_2, s32 param_3, s32 param_4)
{
    u32 r4 = (u32)param_1 + 0x2a4u;
    u32 r5 = param_2;
    u32 r6 = (u32)param_3;
    u32 r7 = (u32)param_4;
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = sh4_r(13);
    u32 r14 = sh4_r(14);
    u32 fb = 0x8cffdfe0u; /* r15 after sts.l PR,@-r15 and add #-0x1c,r15 */
    TcArgs args = {{0u, 0u, 0u, 0u},
                   {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                   {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                   {0u, 0u, 0u, 0u}};

    r6 = r6 << 2;
    r7 = r7 << 2;
    wr32(fb + 0x4u, r5);
    wr32(fb + 0x8u, r6);
    wr32(fb + 0xcu, r7);
    r2 = rd32(r4 - 4u);
    wr32(fb + 0x10u, r2);
    wr32(r4 + 0x14u, 0u);
    r3 = rd32(r5);
    wr32(fb + 0x18u, r3);
    r2 = rd32(r4 + 0xe18u);
    wr32(fb + 0x14u, r2);
    r5 = 0u;

    do {
        r5 = r5 << 2;
        r2 = rd32(fb + 0x18u);
        r5 = r5 + (r4 + 0xe1cu);
        r12 = rd32(r2);
        r2 = r2 + 4u;
        r11 = rd32(r2);
        r2 = r2 + 4u;
        wr32(fb + 0x18u, r2);
        r2 = rd32(fb + 0x14u);
        r0 = rd32(r5);
        r6 = (u32)(s32)(s16)rd16(r2) >> 1;
        wr32(r4 + 0x4u, r2);
        wr32(r4 + 0x8u, r0);
        r6 = rd32(r0 + r6);
        r1 = rd32(r4 + 0x1cu);
        wr32(r4 + 0x18u, r1);

        sh4_set_r(11, r11);
        sh4_set_r(12, r12);
        sh4_set_r(13, r13);
        sh4_set_r(14, r14);
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        (void)tc_call(r6, &args);

        r3 = rd32(fb + 0x18u);
        r2 = rd32(fb + 0x8u);
        r3 = r3 - 4u;
        wr32(r3, r11);
        r14 = r14 + r2;
        r3 = r3 - 4u;
        wr32(r3, r12);
        r13 = r13 + r2;
        r5 = rd32(r4 + 0x14u) + 1u;
        r2 = rd32(fb + 0x10u);
        wr32(r4 + 0x14u, r5);
    } while ((s32)r5 < (s32)r2);

    r1 = rd32(fb + 0x4u);
    r0 = rd32(fb + 0x18u);
    wr32(r1, r0);

    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);
}
