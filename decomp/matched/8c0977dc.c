#include "tc_rt.h"

s32 fn_8c0977dc(s32 param_1)
{
    TcArgs a = {{0}};
    u32 r0;
    u32 r3;

    /* sts.l PR,@-r15 is not modelled: PR's value is not available to the C code. */
    /* add #-4,r15: r15 = 0x8cffdff8; mov.l r4,@r15 */
    wr32(0x8cffdff8u, (u32)param_1);

    /* mov #1,r5; mov r5,r4; jsr @r3 (0x8c097b64) */
    a.r[0] = 1u;
    a.r[1] = 1u;
    a.s[0] = (u32)param_1;
    r0 = tc_call(0x8c097b64u, &a);

    if ((s32)r0 >= 0) {
        /* mov.l @r15,r3; mov #0,r2; mov.l r2,@(0xc,r3); mov r2,r0 */
        r3 = rd32(0x8cffdff8u);
        wr32(r3 + 0xcu, 0u);
        return 0;
    }

    /* mov.w literal (0xfffff833 after sign extension) -> r0 */
    return (s32)0xfffff833u;
}
