#include "tc_rt.h"

void fn_8c04a9fe(s32 param_1, s32 param_2)
{
    u32 r12 = (u32)param_2;
    s32 r13;

    /* mov.l r4,@r15 : the local at r15 (0x8cffe000 - 20) */
    wr32(0x8cffdfecu, (u32)param_1);

    for (r13 = 0; r13 < (s32)rd32(0x8cffdfecu); r13++) {
        u32 r3 = rd32(r12 + 8u);
        u32 r5 = rd32(r3 + (u32)r13 * 140u + 4u);

        if (r5 != 0) {
            TcArgs args = {0};
            args.r[0] = 0x8c0a7328u;
            args.r[1] = r5;
            (void)tc_call(0x8c06ea36u, &args);
        }
    }
}
