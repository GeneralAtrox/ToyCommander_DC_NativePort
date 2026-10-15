#include "tc_rt.h"

u32 fn_8c050984(s32 param_r4, u32 param_r5, s32 param_r6)
{
    TcArgs args = { 0 };
    u32 a;
    u32 p;
    u32 n;
    u32 x;
    u32 r1;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 r11;
    u32 r12;
    s32 fpul;
    f32 f0;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;

    if (param_r4 == 0) {
        return 0;
    }
    a = rd32((u32)param_r4 + 0x38);
    if (a == 0) {
        return 0;
    }
    p = rd32(a + 0x5c);
    if (p == 0) {
        return 0;
    }

    r9 = param_r5;
    r7 = 0;
    r11 = 0;
    r5 = p + 8;
    r3 = rd32(r5);
    x = rd32(a + 0x930);
    r5 = r5 + r3;
    r6 = (u32)param_r6;
    if (x != 0) {
        r6 = rd32(a + 0x930) + 8;
        r3 = rd32(r6);
        r6 = r6 + r3;
    }

    f7 = 1.0f;
    f6 = rdf32(0x8c050aa0);
    r12 = 0;
    n = rd32(rd32(a + 0x5c) + 4);
    if (n == 0) {
        return 0;
    }

    for (;;) {
        if (r12 == rd32(rd32(a + 0x5c) + 4) - 1) {
            r5 = rd32(a + 0x5c) + 8;
        }
        r3 = rd8(r5);
        r7 = rd32(r5 + 4);
        x = rd32(a + 0x930);
        r5 = r5 + r3;
        if (x != 0) {
            if (r12 == rd32(rd32(a + 0x5c) + 4) - 1) {
                r6 = rd32(a + 0x930) + 8;
            }
            f3 = (f32)(s32)r7;
            if ((s32)r7 < 0) {
                f3 = f3 + 4294967296.0f;
            }
            r1 = rd8(r6 + 1);
            f5 = rdf32(a + 0x934);
            f2 = (f32)r1;
            f0 = -f5;
            f0 = f0 + f7;
            f2 = f2 * f0;
            f0 = f5;
            f2 = f0 * f3 + f2;
            f4 = f2;
            f3 = f4;
            if (f2 > f6) {
                f2 = rdf32(0x8c050aa8);
                f3 = f3 + f2;
            }
            fpul = sh4_ftrc(f3);
            r1 = rd8(r6);
            r7 = (u32)fpul;
            args.r[0] = (u32)param_r4;
            args.r[1] = r5;
            args.r[2] = r6;
            args.r[3] = r7;
            args.rlo[0] = 4;
            args.rlo[1] = r1;
            r6 = r6 + tc_call(0x8c067c64, &args);
        }

        if (r11 + r7 > r9) {
            args.r[0] = (u32)param_r4;
            args.r[1] = r12;
            args.r[2] = r11;
            args.r[3] = r7;
            (void)tc_call(0x8c050934, &args);
            args.r[0] = a;
            args.r[1] = r9;
            args.r[2] = r11;
            args.r[3] = r7;
            (void)tc_call(0x8c06f78c, &args);
            return 1;
        }

        r12 = r12 + 1;
        r11 = r11 + r7;
        if (r12 >= rd32(rd32(a + 0x5c) + 4)) {
            return 0;
        }
    }
}
