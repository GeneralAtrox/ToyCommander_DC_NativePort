#include "tc_rt.h"

u32 fn_8c080e02(u32 param_1)
{
    u32 p = param_1;
    u32 q;
    u32 r3;
    u32 a;
    u32 c;
    u32 d;
    u32 e;
    u32 r5;
    u32 r6;

    q = rd32(p + 4);

    r3 = rd32(p);
    r3 = r3 - (u32)rd16(q + 0xa);
    wr32(p, r3);
    r3 = r3 - (u32)rd16(q + 0xc);
    wr32(p, r3);
    r3 = r3 - (u32)rd16(q + 0xe);
    wr32(p, r3);

    if ((s32)r3 <= 0) {
        r6 = 0;
    } else {
        r5 = q + 0x14;
        if ((rd8(q + 8) & 1u) != 0) {
            a = (u32)rd16(q + 0xa);
            r5 = r5 + 36u * a;
            c = (u32)rd16(q + 0xc);
            r5 = r5 + 48u * c;
            d = (u32)rd16(q + 0xe);
            if ((s32)d > 0) {
                do {
                    e = (u32)rd16(r5);
                    r5 = r5 + 4u + 12u * e;
                    d = d - 1u;
                } while ((s32)d > 0);
            }
        } else {
            a = (u32)rd16(q + 0xa);
            r5 = r5 + 12u * a;
            c = (u32)rd16(q + 0xc);
            r5 = r5 + 16u * c;
            d = (u32)rd16(q + 0xe);
            if ((s32)d > 0) {
                do {
                    e = (u32)rd16(r5);
                    r5 = r5 + 4u + 4u * e;
                    d = d - 1u;
                } while ((s32)d > 0);
            }
        }
        r6 = r5;
    }

    wr32(p + 4, r6);
    return r6;
}
