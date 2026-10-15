#include "tc_rt.h"

void fn_8c05cd80(u32 param_1, s32 param_2)
{
    /* r15 at entry is 0x8cffe000; 7 pushes (28 bytes) and add #-0x18 give 0x8cffdfcc */
    u32 sp = 0x8cffdfccu;
    u32 cur = param_1;
    s32 count = param_2;
    u32 out = rd32(0x8c0fcfe0u);
    TcArgs a = {0};
    u32 p0;
    u32 p1;
    u32 ret;

    while (count > 0) {
        p0 = rd16(cur);
        p1 = rd16(cur + 2u);

        /* call through the function pointer stored at 0x8c0fc3ec */
        a.r[0] = sp;
        a.r[1] = rd32(0x8c0fc38cu) + p0 * 12u;
        a.r[2] = rd32(0x8c0fc394u) + p1 * 12u;
        tc_call(rd32(0x8c0fc3ecu), &a);

        /* call 0x8c055038 with r4 = sp + 12 */
        a.r[0] = sp + 12u;
        ret = tc_call(0x8c055038u, &a);

        wr32(out, ret | rd32(0x8c0fc3b4u));
        out += 4u;
        count -= 1;
        cur += 4u;
    }

    wr32(0x8c0fcfe0u, out);
}
