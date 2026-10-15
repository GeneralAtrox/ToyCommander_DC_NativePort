#include "tc_rt.h"

u32 fn_8c01d988(u32 param_1)
{
    u32 sp;
    u32 first;
    u32 second;
    TcArgs args = {0};

    /* sts.l PR,@-r15 ; add #-0x8,r15 : r15 = entry r15 - 12 */
    sp = 0x8cffe000u - 12u;

    /* bsr 0x8c01ca2c with r4 = param_1; the delay slot stores r4 at @r15 */
    wr32(sp, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    wr32(sp + 4u, first);

    /* bsr 0x8c01ca2c with r4 = @r15 */
    args.r[0] = rd32(sp);
    second = tc_call(0x8c01ca2c, &args);

    /* jsr 0x8c01fa0e with r4 = @(4,r15), r5 = second result */
    args.r[0] = rd32(sp + 4u);
    args.r[1] = second;
    (void)tc_call(0x8c01fa0e, &args);

    /* lds.l @r15+,PR ; rts ; mov #0,r0 */
    return 0;
}
