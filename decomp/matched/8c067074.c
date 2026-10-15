#include "tc_rt.h"

u32 fn_8c067074(s32 param_1, s32 param_2, u32 param_3, u32 param_4)
{
    /* r15 after the prologue: frame slots @(0,r15) = param_4, @(4,r15) = param_3 */
    u32 sp = 0x8cffdff0u;
    u32 r13 = 0x8c0ff0e4u + 92u * (u32)param_1;
    u32 target;
    u32 i;
    TcArgs args = { 0 };

    wr32(sp + 4u, param_3);
    wr32(sp, param_4);
    wr32(r13 + 16u, param_3);
    wr32(r13 + 12u, param_4);
    wr32(r13 + 8u, (u32)param_2);

    if (param_2 == 11 || param_2 == 12 || param_2 == 7) {
        target = rd32(r13 + 80u);
        if (target != 0u) {
            args.r[0] = (u32)param_1;
            args.r[1] = param_3;
            args.r[2] = param_4;
            args.r[3] = param_4;
            for (i = 0u; i < 8u; i++) {
                args.s[i] = rd32(sp + 4u * i);
            }
            (void)tc_call(target, &args);
        }
    }
    return 0u;
}
