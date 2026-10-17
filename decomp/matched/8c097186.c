#include "tc_rt.h"

static u32 call3(u32 target, u32 a0, u32 a1, u32 a2)
{
    TcArgs a = { { a0, a1, a2, 0u }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &a);
}

s32 fn_8c097186(u32 param_1, u32 param_2, s32 param_3)
{
    u32 r14 = param_2;
    s32 r13 = param_3;
    u32 r10 = 0u;
    u32 r12;
    u32 r9;
    u32 r3;
    u32 r11;
    u32 r4;
    u32 q;
    u32 iv6;
    u32 f4;

    r12 = rd32(0x8c0b0228u);
    if (r12 != 0u) {
        wr32(0x8c0b0228u, 0u);
        (void)fn_8c097186(param_1, 0u, (s32)r12);
    }

    if (r13 == 0) {
        return 0;
    }

    r12 = 0x8c11546cu;
    r9 = 0x8c115470u;
    r3 = rd32(r9);
    f4 = r3;
    r11 = rd32(r12) - r3;
    if (r11 != 0u) {
        if ((s32)r11 >= r13) {
            r11 = (u32)r13;
        }
        if (r14 != 0u) {
            (void)call3(0x8c094850u, r14, f4 + rd32(0x8c0b0224u), r11);
            r14 += r11;
        }
        r3 = rd32(r9);
        r13 = (s32)((u32)r13 - r11);
        r10 = r11;
        wr32(r9, r3 + r11);
    }

    if ((s32)r13 >= 2048 && (r14 & 3u) == 0u) {
        q = (u32)(r13 >> 11);
        iv6 = q << 11;
        if (r14 == 0u) {
            (void)call3(0x8c0b288eu, param_1, q, 1u);
            r4 = iv6;
        } else {
            f4 = r14 & 0x1fu;
            if (f4 != 0u) {
                (void)call3(0x8c0be046u, r14, 1u, 0u);
            }
            (void)call3(0x8c0bdb94u, r14, iv6, 0u);
            if (f4 != 0u) {
                r4 = call3(0x8c0b2932u, param_1, q, r14);
                if ((s32)r4 >= 0) {
                    r4 = q;
                }
            } else {
                do {
                    r4 = call3(0x8c0b2a98u, param_1, q, r14);
                } while (r4 == 0u);
            }
            if ((s32)r4 < 0) {
                if ((s32)r10 > 0) {
                    return (s32)r10;
                }
                return (s32)r4;
            }
            r4 = r4 << 11;
            r14 += r4;
        }
        r13 = (s32)((u32)r13 - r4);
        r10 += r4;
    }

    if ((s32)r13 > 0) {
        (void)call3(0x8c0bdb94u, rd32(0x8c0b0224u), 2048u, 0u);
        (void)call3(0x8c097114u, param_1, 1u, 0u);
        do {
            r4 = call3(0x8c0b2932u, param_1, 1u, rd32(0x8c0b0224u));
            if ((s32)r4 < 0) {
                wr32(r9, 0u);
                wr32(r12, 0u);
                if ((s32)r10 > 0) {
                    return (s32)r10;
                }
                return (s32)r4;
            }
            wr32(r12, 2048u);
            if (2048 >= r13) {
                r11 = (u32)r13;
            } else {
                r11 = rd32(r12);
            }
            if (r14 != 0u) {
                (void)call3(0x8c094850u, r14, rd32(0x8c0b0224u), r11);
                r14 += r11;
            }
            r13 = (s32)((u32)r13 - r11);
            wr32(r9, r11);
            r10 += r11;
        } while ((s32)r13 > 0);
    }

    return (s32)r10;
}
