#include "tc_rt.h"

s32 fn_8c067aa6(u32 param_1, u32 param_2, u32 param_3, u32 param_4, s32 param_5, s32 param_6)
{
    TcArgs a = {0};
    s32 n;
    s32 i;
    u32 r10;
    u32 r12;
    u32 r13;

    n = (s32)(s16)rd16(0x8c10e504);
    if (n == 0) {
        return 0;
    }

    r10 = rd32(param_4) + ((u32)n << 9);
    r10 = r10 + 128;
    if (param_5 != 0 && param_6 != 0) {
        r10 = r10 + 2048;
    }
    if ((r10 & 0x1ff) != 0) {
        r10 = ((r10 >> 9) + 1) << 9;
    }

    a.r[0] = r10;
    a.r[1] = param_2;
    a.r[2] = param_3;
    a.r[3] = param_4;
    r13 = tc_call(0x8c04f0cc, &a);
    if (r13 == 0) {
        return 0;
    }

    a.r[0] = r13;
    a.r[1] = 0x8c10e4c4;
    a.r[2] = 128;
    a.r[3] = param_4;
    tc_call(0x8c04efa8, &a);

    a.r[0] = r13;
    a.r[1] = param_1;
    a.r[2] = 0x10;
    a.r[3] = param_4;
    tc_call(0x8c068370, &a);

    a.r[0] = r13 + 0x10;
    a.r[1] = param_2;
    a.r[2] = 0x20;
    a.r[3] = param_4;
    tc_call(0x8c068370, &a);

    wr32(r13 + 0x48, rd32(param_4));
    if (param_5 != 0 && param_6 != 0) {
        wr16(r13 + 0x44, 3);
    }

    r12 = r13 + 128;
    n = (s32)(s16)rd16(r13 + 0x40);
    if (n > 0) {
        i = 0;
        do {
            a.r[0] = r12;
            a.r[1] = rd32(0x8c10e550 + ((u32)i << 2));
            a.r[2] = 512;
            a.r[3] = param_4;
            tc_call(0x8c04efa8, &a);
            i = i + 1;
            n = (s32)(s16)rd16(r13 + 0x40);
            r12 = r12 + 512;
        } while (i < n);
    }

    if (param_5 != 0 && param_6 != 0) {
        a.r[0] = r12;
        a.r[1] = (u32)param_5;
        a.r[2] = 0x20;
        a.r[3] = param_4;
        tc_call(0x8c04efa8, &a);
        r12 = r12 + 0x20;

        a.r[0] = r12;
        a.r[1] = (u32)param_6;
        a.r[2] = 0x7e0;
        a.r[3] = param_4;
        tc_call(0x8c04efa8, &a);
        r12 = r12 + 0x7e0;
    }

    a.r[0] = r12;
    a.r[1] = param_3;
    a.r[2] = rd32(param_4);
    a.r[3] = param_4;
    tc_call(0x8c04efa8, &a);

    wr32(param_4, r10);
    return (s32)r13;
}
