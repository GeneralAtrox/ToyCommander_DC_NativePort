#include "tc_rt.h"

void fn_8c02111c(s32 param_1, u32 param_r5)
{
    TcArgs args = {0};
    u32 r5;
    u32 r3;

    /* cmp/pz r4; bf -> return: r4 must be >= 0. cmp/ge #4: r4 must be < 4. */
    if (param_1 < 0 || param_1 >= 4) {
        return;
    }

    if (rd32(0x8c0a5ac4u) == 0) {
        /* jsr @r2 (8c03ffa8) with r4 = param_1, r5 = param_r5; then r5 = r0. */
        args.r[0] = (u32)param_1;
        args.r[1] = param_r5;
        r5 = tc_call(0x8c03ffa8u, &args);
    } else {
        /* mul.l r5(620),r4; sts MACL,r5; add r2,r5. */
        r5 = (u32)param_1 * 620u + 0x8c0d5904u;
    }

    r3 = rd32(0x8c0a76c4u);
    wr32(r5 + 284u, r3);
}
