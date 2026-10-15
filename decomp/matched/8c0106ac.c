#include "tc_rt.h"

void fn_8c0106ac(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 r6;

    /* 8c0106ac-8c0106b2: r6 = [param_1 + 0x10c]; r3 = [r6 + 0x74] */
    r6 = rd32((u32)param_1 + 0x10c);

    /* 8c0106b4-8c0106b6: if (param_2 == [r6 + 0x74]) return */
    if ((u32)param_2 == rd32(r6 + 0x74)) {
        return;
    }

    /* 8c0106b8: [r6 + 0x74] = param_2 */
    wr32(r6 + 0x74, (u32)param_2);

    /* 8c0106ba-8c0106c0: if ([r6 + 0x78] != 0) return; else bt to 8c010678 (tail jump) */
    if (rd32(r6 + 0x78) != 0) {
        return;
    }

    args.r[0] = (u32)param_1;
    args.r[1] = (u32)param_2;
    args.r[2] = r6;
    args.r[3] = 0;
    (void)tc_call(0x8c010678, &args);
}
