#include "tc_rt.h"

/* bsr 0x8c01ca2c with r4 = arg; the result comes back in r0 */
static u32 call_ca2c(u32 arg)
{
    TcArgs args = {0};
    args.r[0] = arg;
    return tc_call(0x8c01ca2c, &args);
}

/* jsr @r3 (0x8c01ed50) with r4..r7 set; the original ignores r0 afterwards */
static void call_ed50(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(0x8c01ed50, &args);
}

u32 fn_8c01d6ae(u32 param_1)
{
    /* The prologue (mov.l r13,@-r15; sts.l PR,@-r15; add #-0xc,r15) leaves r15 at 0x8cffdfec.
     * The saved r13 and PR are not written here: their values are the caller's, which this
     * function cannot see. */
    u32 c0;
    u32 c1;
    u32 c2;
    u32 c3;
    u32 a0;
    u32 a1;
    u32 a2;

    c0 = call_ca2c(param_1);
    wr32(0x8cffdfec, c0);           /* mov.l r0,@r15 */

    c1 = call_ca2c(param_1);
    wr32(0x8cffdff0, c1);           /* mov.l r0,@(0x4,r15) */

    c2 = call_ca2c(param_1);
    wr32(0x8cffdff4, c2);           /* mov.l r0,@(0x8,r15) */

    c3 = call_ca2c(param_1);        /* r0 -> r7 */

    a1 = rd32(0x8cffdff0);          /* mov.l @(0x4,r15),r5 */
    a2 = rd32(0x8cffdff4);          /* mov.l @(0x8,r15),r6 */
    a0 = rd32(0x8cffdfec);          /* mov.l @r15,r4 (delay slot of jsr) */
    call_ed50(a0, a1, a2, c3);

    return 0;                       /* mov #0x0,r0 */
}
