#include "tc_rt.h"

u32 fn_8c077ab2(u32 param_r4, u32 param_r5)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 res;

    /* bsr 0x8c077098: r4 and r5 pass through unchanged */
    a.r[0] = param_r4;
    a.r[1] = param_r5;
    res = tc_call(0x8c077098u, &a);

    /* mov r0,r4 ; tst r4,r4 ; bt LAB_8c077ac6 */
    if (res == 0) {
        return 0;
    }

    /* mov #0x4c,r0 ; mov.l @(r0,r4),r0 */
    return rd32(res + 0x4cu);
}
