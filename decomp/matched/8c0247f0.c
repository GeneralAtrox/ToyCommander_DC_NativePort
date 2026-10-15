#include "tc_rt.h"

void fn_8c0247f0(void)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0 } };
    u32 sum;
    s32 lim;

    wr32(0x8c0d20c4, 1);
    wr32(0x8c0d20c0, 0);
    lim = sh4_ftrc(rdf32(0x8c0fc434));
    if (0 > lim) {
        return;
    }
    do {
        wr32(0x8c0d20c4, rd32(0x8c0d20c4) + 2);
        a.r[0] = 0;
        a.r[1] = rd32(0x8c0d20c0);
        (void)tc_call(0x8c04c024, &a);
        sum = rd32(0x8c0d20c0) + rd32(0x8c0d20c4);
        wr32(0x8c0d20c0, sum);
        lim = sh4_ftrc(rdf32(0x8c0fc434));
    } while ((s32)sum <= lim);
}
