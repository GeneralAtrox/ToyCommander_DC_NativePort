#include "tc_rt.h"

void fn_8c057ac0(void)
{
    TcArgs args = {0};
    u32 r0;

    if (rd32(0x8c0fc0c4u) == 0) {
        do {
            /* delay slot of jsr: mov.l @r12,r4 runs on every pass, before the call */
            args.r[0] = rd32(0x8c0fcec4u);
            r0 = tc_call(0x8c06cbe4u, &args);
        } while (r0 != 0x69u);
    }
}
