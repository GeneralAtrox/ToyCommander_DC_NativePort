#include "tc_rt.h"

u32 fn_8c01e634(u32 param_1)
{
    /* sts.l PR,@-r15 ; add #-0x8,r15 : frame base is entry r15 (0x8cffe000) - 12 */
    u32 sp = 0x8cffe000u - 12u;
    TcArgs args;
    u32 r0_first;
    u32 r0_second;

    /* mov.l r4,@r15 */
    wr32(sp, param_1);

    /* jsr 0x8c01ca2c with r4 = param_1 */
    args.r[0] = param_1;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    r0_first = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 4u, r0_first);

    /* mov.l @r15,r4 (delay slot) ; jsr 0x8c01ca2c */
    args.r[0] = rd32(sp);
    r0_second = tc_call(0x8c01ca2c, &args);

    /* mov r0,r5 ; mov.l @(0x4,r15),r4 (delay slot) ; jsr 0x8c0241d0 */
    args.r[1] = r0_second;
    args.r[0] = rd32(sp + 4u);
    (void)tc_call(0x8c0241d0, &args);

    /* add #0x8,r15 ; lds.l @r15+,PR ; rts ; mov #0x0,r0 */
    return 0u;
}
