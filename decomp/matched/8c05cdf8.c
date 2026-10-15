#include "tc_rt.h"

u32 fn_8c05cdf8(s32 param_1)
{
    TcArgs a = {0};
    u32 base = (u32)param_1;
    u32 frame = 0x8cffdfdcu;
    u32 p;
    u32 v;
    u32 pick;
    u32 r;

    a.r[0] = base;
    (void)tc_call(0x8c053f5c, &a);

    a.r[0] = frame;
    a.r[1] = rd32(base + 0x34);
    (void)tc_call(0x8c060cb8, &a);

    if (rd32(frame + 4) == 0) {
        return 0;
    }

    wr32(base + 0x40, rd32(0x8c0fcfe0));

    do {
        a.r[0] = rd32(frame);
        r = tc_call(0x8c05327c, &a);

        p = rd32(0x8c0fc398);
        v = rd32(p);
        wr32(p, v & 0xfffffffbu);

        if (r == 0) {
            pick = 0x8c05cc8cu;
        } else if ((v & 0x10u) == 0) {
            pick = 0x8c05cd80u;
        } else {
            pick = 0x8c05cd02u;
        }

        a.r[0] = frame;
        a.r[1] = pick;
        r = tc_call(0x8c060cc4, &a);

        wr32(rd32(0x8c0fc398), v);
    } while (r != 0);

    return 1;
}
