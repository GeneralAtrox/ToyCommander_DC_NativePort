#include "tc_rt.h"

u32 fn_8c06df20(u32 param_1, s32 param_2, u32 param_3)
{
    /* Frame slot at r15 after the prologue: 0x8cffe000 - 24. */
    u32 sp = 0x8cffdfe8u;
    u32 i;
    TcArgs a = {0};

    wr32(sp, param_3);

    if (param_2 == 0) {
        a.r[0] = 0x8c0a8958u;
        a.r[1] = 0u;
        a.r[2] = 0x20u;
        (void)tc_call(0x8c08ed9au, &a);
        a.r[0] = 0x8c0a8978u;
        (void)tc_call(0x8c08ed9au, &a);
        return 0u;
    }

    i = 0u;
    do {
        if (rd32(0x8c0a8978u + i * 4u) == 0u) {
            wr32(0x8c0a8958u + i * 4u, param_1);
            wr32(0x8c0a8978u + i * 4u, (u32)param_2);
            a.r[0] = i;
            a.r[1] = rd32(sp);
            (void)tc_call(0x8c08df82u, &a);
            return i;
        }
        i++;
    } while (i < 8u);

    return 0xffffffffu;
}
