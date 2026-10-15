#include "tc_rt.h"

void fn_8c036e5c(u32 param_r4)
{
    /* 8c036e5c: mov.l 0x8c036f28,r3 (= 0x8c027bd6); jmp @r3; nop
     * Tail call: r4 passes through unchanged, and the callee returns to our caller. */
    TcArgs args = {0};
    args.r[0] = param_r4;
    tc_call(0x8c027bd6, &args);
}
