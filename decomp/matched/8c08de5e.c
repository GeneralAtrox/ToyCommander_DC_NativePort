#include "tc_rt.h"

u32 fn_8c08de5e(s32 param_1, u32 param_2)
{
    u32 sp;
    u32 first;
    u32 target;
    s32 second;
    u32 addr;
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};

    /* frame: locals at sp+0 (param_2), sp+4 (param_1), sp+8 (first result) */
    sp = 0x8cffe000u - 24u;
    wr32(sp + 0u, param_2);
    wr32(sp + 4u, (u32)param_1);

    /* bsr 0x8c08df1c with r4 = param_2 */
    a.r[0] = param_2;
    first = tc_call(0x8c08df1cu, &a);
    wr32(sp + 8u, first);

    /* jsr @(0x3c,param_1) with r4 = param_1, r5 = param_2 */
    target = rd32((u32)param_1 + 0x3cu);
    a.r[0] = (u32)param_1;
    a.r[1] = param_2;
    second = (s32)tc_call(target, &a);

    if (second == -1)
    {
        return 0x8c08dd30u;
    }

    addr = 0x8c1138c8u + first * 0x6cu + (u32)second * 12u;
    return rd32(addr + 4u);
}
