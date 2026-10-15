#include "tc_rt.h"

void fn_8c0111b0(void)
{
    TcArgs a = {{0, 0, 0, 0}, {0}, {0}};
    u32 base;
    u32 v;
    u32 r13;
    u32 ret;

    base = rd32(0x8c0c78a0);
    v = rd32(base + 276);
    if (v == 0) {
        return;
    }
    v = rd32(base + 184);
    wr32(0x8c0fcfe0, v);
    base = rd32(0x8c0c78a0);
    r13 = rd32(base + 264);
    if (r13 == 0) {
        return;
    }
    do {
        a.r[0] = r13 + 204;
        a.r[1] = rd32(0x8c0a76c4);
        tc_call(0x8c05078c, &a);
        a.r[0] = r13;
        ret = tc_call(0x8c010e1e, &a);
        a.r[0] = r13 + 204;
        a.r[1] = ret;
        a.r[2] = 3;
        tc_call(0x8c05ba5a, &a);
        v = rd32(0x8c0fcfe0);
        base = rd32(0x8c0c78a0);
        wr32(base + 184, v);
        a.r[0] = r13 + 4;
        ret = tc_call(0x8c04472a, &a);
        if (ret == 0) {
            a.r[0] = r13;
            r13 = tc_call(0x8c010f10, &a);
        } else {
            r13 = rd32(r13 + 2640);
        }
    } while (r13 != 0);
}
