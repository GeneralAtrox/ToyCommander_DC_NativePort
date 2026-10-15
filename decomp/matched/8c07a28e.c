#include "tc_rt.h"

void fn_8c07a28e(s32 param_1, s32 param_2)
{
    u32 base = (u32)param_1;
    u32 dbase = (u32)param_2;
    u32 r13;
    s32 r7;
    u32 r6;
    u32 a;
    u32 m;
    u32 f;

    r13 = rd32(dbase + 0x50);
    r7 = (s32)rd32(base + 0x4);
    r6 = rd32(base + 0x20);

    while (r7 > 0) {
        if (rd32(r6 + 0x10) == 8) {
            u32 r2 = rd32(r6 + 0x1c);
            u32 r3 = rd32(dbase + 0x1c);
            if (r2 != r3) {
                if ((r13 & 1) != 0) {
                    a = rd32(r6 + 0x28);
                    m = rd32(r6 + 0x2c);
                    wr32(a, rd32(a) & ~m);
                }
            }
            r13 = r13 >> 1;
        }
        r7 = r7 - 1;
        r6 = r6 + 0x54;
    }

    f = rd32(dbase + 0x14);
    if ((f & 0x800) == 0) {
        a = rd32(dbase + 0x28);
        m = rd32(dbase + 0x2c);
        wr32(a, rd32(a) | m);
    } else {
        a = rd32(dbase + 0x28);
        m = rd32(dbase + 0x2c);
        wr32(a, rd32(a) & ~m);
    }
}
