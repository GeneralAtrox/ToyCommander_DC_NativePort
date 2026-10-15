#include "tc_rt.h"

u32 fn_8c01d548(u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    TcArgs args2 = {{0, 0, 0, 0}, {0}};
    u32 r0;

    /* bsr 0x8c01ca2c, r4 passed through unchanged */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r4 (delay slot of jsr @r2), jsr 0x8c01ff98 */
    args2.r[0] = r0;
    (void)tc_call(0x8c01ff98, &args2);

    /* mov #0x0,r0 (delay slot of rts) */
    return 0;
}
