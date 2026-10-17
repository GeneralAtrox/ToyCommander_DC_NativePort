#include "tc_rt.h"

u32 fn_8c097b64(u32 param_1)
{
    TcArgs a = {0};
    u32 r;

    /* sts.l PR,@-r15 / add #-4,r15 / mov.l r4,@r15 */
    wr32(0x8cffdff8u, param_1);

    /* jsr 8c08df64 (no arguments compared) */
    (void)tc_call(0x8c08df64u, &a);

    /* jsr 8c09acc0; result stored to global 8c0b022c */
    r = tc_call(0x8c09acc0u, &a);
    wr32(0x8c0b022cu, r);

    /* jsr 8c06df20(0, 0, 0) */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    (void)tc_call(0x8c06df20u, &a);

    /* global 8c115478 = param_1; jsr 8c04c18c(param_1, 0x68, 0) */
    wr32(0x8c115478u, param_1);
    a.r[0] = param_1;
    a.r[1] = 0x68u;
    a.r[2] = 0;
    r = tc_call(0x8c04c18cu, &a);

    /* global 8c115474 = result */
    wr32(0x8c115474u, r);

    if (r == 0) {
        return 0xfffffffcu;
    }

    /* jsr 8c09c5e6 */
    (void)tc_call(0x8c09c5e6u, &a);
    return 0;
}
