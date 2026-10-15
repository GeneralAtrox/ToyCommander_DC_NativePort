#include "tc_rt.h"

void fn_8c041094(u32 param_r4)
{
    TcArgs a1 = {0};
    TcArgs a2 = {0};
    TcArgs a3 = {0};
    u32 sp = 0x8cffe000u;
    u32 fb;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r2;
    u32 ret;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;

    /* prologue: mov.l r13..r9,@-r15, then sts.l PR (not modelled), add #-0x18,r15 */
    wr32(sp - 0x4u, sh4_r(13));
    wr32(sp - 0x8u, sh4_r(12));
    wr32(sp - 0xcu, sh4_r(11));
    wr32(sp - 0x10u, sh4_r(10));
    wr32(sp - 0x14u, sh4_r(9));
    fb = sp - 0x30u;

    r10 = param_r4;
    r12 = param_r4 + 0x28u;
    wr32(r10 + 0x4u, r12);
    r11 = rd32(r10);

    if ((s32)r11 > 0) {
        for (;;) {
            r13 = r12;
            r2 = rd32(r13);
            if ((s32)r2 > 0) {
                a1.r[0] = rd32(r13);
                sh4_set_r(14, sh4_r(14));
                ret = tc_call(0x8c040e98u, &a1);
                wr32(r13, ret);
                if (ret != 0u) {
                    a2.r[0] = fb;
                    a2.r[1] = rd32(r13);
                    (void)tc_call(0x8c05628cu, &a2);

                    f1 = rdf32(fb + 0x10u);
                    f2 = rdf32(r13 + 0x4u);
                    f2 = f2 + f1;
                    wrf32(r13 + 0x4u, f2);

                    f2 = rdf32(r13 + 0xcu);
                    f3 = rdf32(fb + 0x10u);
                    f2 = f2 + f3;
                    wrf32(r13 + 0xcu, f2);

                    f2 = rdf32(r13 + 0x8u);
                    f3 = rdf32(fb + 0x14u);
                    f2 = f2 + f3;
                    wrf32(r13 + 0x8u, f2);

                    f2 = rdf32(r13 + 0x10u);
                    f3 = rdf32(fb + 0x14u);
                    f2 = f2 + f3;
                    wrf32(r13 + 0x10u, f2);
                }
            }
            r11 = r11 - 1u;
            r12 = r12 + 0x28u;
            if (!((s32)r11 > 0)) {
                break;
            }
        }
    }

    f5 = 1.0f;
    f5 = f5 + f5;
    f6 = rdf32(0x8c0412dcu);
    f4 = 1.0f;
    a3.r[0] = r10;
    a3.fr[0] = f4;
    a3.fr[1] = f5;
    a3.fr[2] = f6;
    (void)tc_call(0x8c052568u, &a3);
}
