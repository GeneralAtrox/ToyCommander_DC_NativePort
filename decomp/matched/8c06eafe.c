#include "tc_rt.h"

void fn_8c06eafe(u32 param_1)
{
    u32 r12;
    u32 r13;
    u32 target;
    u32 r0;
    TcArgs a = {0};

    r12 = param_1;
    if (rd32(r12 + 0x18) == 0) {
        return;
    }
    r13 = rd32(r12);
    if (r13 == 0) {
        return;
    }
    do {
        target = rd32(r12 + 0x18);
        a.r[0] = rd32(r13 + 4);
        a.r[1] = r13 + 0x10;
        a.r[2] = r13 + 8;
        r0 = tc_call(target, &a);
        wr32(r13 + 4, r0);
        r13 = rd32(r13);
    } while (r13 != 0);
}
