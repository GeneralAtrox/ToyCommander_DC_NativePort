#include "tc_rt.h"

u32 fn_8c070a4e(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    TcArgs args = {0};
    u32 r0;

    /* sts.l PR,@-r15 is not modelled: PR is not available to the C code. */

    /* jsr @r3 : call 0x8c070ac0 with r4..r7 unchanged */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    args.r[3] = param_r7;
    r0 = tc_call(0x8c070ac0u, &args);

    /* cmp/eq #2,r0 ; bf/s LAB_8c070a62 ; mov r0,r4 */
    if (r0 == 2u) {
        /* LAB_8c070a5c: lds.l @r15+,PR ; rts ; mov #1,r0 */
        return 1u;
    }

    /* LAB_8c070a62 */
    wr32(0x8c0fc3c0u, r0);
    return 0u;
}
