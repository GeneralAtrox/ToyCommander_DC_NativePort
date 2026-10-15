#include "tc_rt.h"

u32 fn_8c04bb78(u32 param_1)
{
    TcArgs a = {0};
    u32 r13 = param_1;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 base;

    /* 8c04bb88..8c04bb8e */
    if (rd16(r13 + 0x8) != 1) {
        return 0;
    }
    /* 8c04bb90..8c04bb94 */
    if (rd16(r13 + 0xa) != 0) {
        return 1;
    }
    /* 8c04bb96..8c04bb9a */
    if (rd32(r13) == 0) {
        return 1;
    }

    /* 8c04bb9c..8c04bbc4 */
    base = r13 + 0x7c;
    r4 = rd32(r13 + 0x74) - 1;
    r8 = 140u * r4;
    r5 = (r4 << 2) + base;
    r3 = rd32(r13 + 0x78);
    r8 = r8 + r3;
    r12 = r5;
    r11 = r5;
    r9 = 1;
    r10 = 0;

    if (r12 >= base) {
        do {
            /* 8c04bbc8..8c04bbd2 */
            r4 = rd32(r12);
            if (rd8(r8 + 2) == 0) {
                r9 = r10;
            }
            /* 8c04bbd2..8c04bbec */
            if (r4 != 0xffffffffu) {
                /* 8c04bbda..8c04bbe6 */
                a.r[0] = r4;
                if (tc_call(0x8c04ace2, &a) == 0) {
                    /* 8c04bbe8..8c04bbea */
                    wr32(r11, 0xffffffffu);
                } else {
                    r9 = r10;
                }
            }
            /* 8c04bbec..8c04bbfa */
            r12 = r12 - 4;
            r11 = r11 - 4;
            r8 = r8 - 140u;
        } while (r12 >= base);
    }

    /* 8c04bbfc..8c04bc06 */
    if (r9 == 0) {
        return 1;
    }
    a.r[0] = r13;
    a.r[1] = 156;
    (void)tc_call(0x8c04eed8, &a);
    /* 8c04bc08..8c04bc0a */
    return 0;
}
