#include "tc_rt.h"

void fn_8c0748f2(u32 param_1, s32 param_2)
{
    u32 r13;
    u32 r12;
    u32 r11;
    s32 i;
    s32 n;
    s32 nm1;
    u32 src;
    u32 k;
    TcArgs a = {0};

    r13 = param_1;
    r12 = rd32(r13 + 4u);
    if (r12 == 0u) {
        return;
    }
    n = (s32)rd32(r13);
    if (n <= 0) {
        return;
    }
    i = 0;
    for (;;) {
        if ((s32)rd32(r12 + 0x24u) == param_2) {
            r11 = rd32(r12);
            if (r11 != 0u) {
                a.r[0] = r11;
                a.r[1] = (u32)param_2;
                a.r[2] = 0u;
                a.r[3] = 0u;
                if (rd32(0x8c0a7788u) == 2u) {
                    (void)tc_call(0x8c058d26u, &a);
                }
                (void)tc_call(0x8c04f102u, &a);
            }
            n = (s32)rd32(r13);
            if (i < n - 1) {
                nm1 = n - 1;
                src = rd32(r13 + 4u) + (u32)nm1 * 0x28u;
                for (k = 0u; k < 40u; k += 4u) {
                    wr32(r12 + k, rd32(src + k));
                }
            }
            wr32(r13, rd32(r13) - 1u);
            return;
        }
        n = (s32)rd32(r13);
        i = i + 1;
        if (i >= n) {
            return;
        }
        r12 = r12 + 0x28u;
    }
}
