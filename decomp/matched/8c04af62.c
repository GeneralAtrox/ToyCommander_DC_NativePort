#include "tc_rt.h"

u32 fn_8c04af62(u32 param_1)
{
    u32 r6;
    u32 r5;
    u32 r11;
    u32 r12;
    s32 r7;
    s32 n;
    s32 j;
    f32 f2;
    f32 f3;

    r12 = 0;
    n = (s32)rd32(param_1);
    if (n > 0) {
        do {
            r6 = r12 * 140u + rd32(param_1 + 8);
            r11 = rd32(r6 + 0x20);
            if ((rd8(r6) & 1u) == 0) {
                r7 = 1;
            } else {
                r7 = (s32)rd8(r6 + 3);
            }
            r5 = r6 + 0x2c;
            if (r7 > 0) {
                j = 0;
                do {
                    f2 = rdf32(r5 + 4);
                    j += 1;
                    f3 = (f32)(s32)r11;
                    f2 = f2 * f3;
                    wrf32(r5 + 4, f2);
                    r5 += 0xc;
                } while (j < r7);
            }
            r12 += 1;
            n = (s32)rd32(param_1);
        } while ((s32)r12 < n);
    }
    return 1;
}
