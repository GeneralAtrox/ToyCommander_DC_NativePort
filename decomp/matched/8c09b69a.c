#include "tc_rt.h"

void fn_8c09b69a(s32 param_1)
{
    u32 b = (u32)param_1;
    u32 x = b + 0x10b8u;
    u32 y = b + 0x10d8u;
    u32 r5 = 0;
    u32 r6;
    u32 r3;
    u32 r2;
    u32 r1;
    u32 c;
    u32 t;

    do {
        c = (u32)rd8(b + 0x5du);
        r6 = r5 << 2;
        r3 = x + r6;
        if ((s32)r5 > 0) {
            r1 = rd32(x + ((r5 - 1u) << 2));
        } else {
            r1 = 1u;
        }
        r2 = c * r1;
        r5 = r5 + 1u;
        wr32(r3, r2);

        r2 = rd32(x + r6);
        r3 = y + r6;
        r6 = r5 << 2;
        r1 = 0u;
        t = ((s32)r1 > (s32)r2) ? 1u : 0u;
        r2 = r2 + r1 + t;
        r2 = (u32)(((s32)r2) >> 1);
        wr32(r3, r2);

        r3 = x;
        c = (u32)rd8(b + 0x5du);
        r3 = r3 + r6;
        if ((s32)r5 > 0) {
            r1 = rd32(x + ((r5 - 1u) << 2));
        } else {
            r1 = 1u;
        }
        r2 = c * r1;
        r1 = 0u;
        r5 = r5 + 1u;
        wr32(r3, r2);

        r2 = rd32(x + r6);
        r3 = y + r6;
        t = ((s32)r1 > (s32)r2) ? 1u : 0u;
        r2 = r2 + r1 + t;
        r2 = (u32)(((s32)r2) >> 1);
        t = ((s32)r5 >= 4) ? 1u : 0u;
        wr32(r3, r2);
    } while (t == 0u);

    c = (u32)rd8(b + 0x5du);
    wr8(b + 0x5du, (u8)(c - 1u));
}
