#include "tc_rt.h"

u32 fn_8c067988(s32 param_1, u32 param_r5)
{
    TcArgs args;
    u32 ret;

    /* mul.l r3,r2 with r3 = 0x5c; sts MACL,r4 (low 32 bits) */
    u32 offset = (u32)param_1 * 0x5cu;

    /* delay slot: mov.l @(r0,r4),r4 with r0 = 0x8c0ff0e4 */
    args.r[0] = rd32(0x8c0ff0e4u + offset);
    args.r[1] = param_r5;
    args.r[2] = 0;
    args.r[3] = 0;

    /* jsr @r2 -> 0x8c0b0fb8 */
    ret = tc_call(0x8c0b0fb8u, &args);

    /* tst r0,r0; movt r4; mov r4,r0 */
    return (u32)(ret == 0 ? 1u : 0u);
}
