#include "tc_rt.h"

u32 fn_8c01c278(u32 param_1)
{
    /* r15 at entry is 0x8cffe000. sts.l PR,@-r15 and add #-8,r15 leave r15 = 0x8cffdff4.
     * The PR save slot (0x8cffdffc) is not written here: PR is not visible to this runtime. */
    u32 sp = 0x8cffdff4u;
    TcArgs args = {0};
    u32 first;
    u32 second;

    /* bsr 0x8c01ca2c, delay slot: mov.l r4,@r15 */
    wr32(sp, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2cu, &args);

    /* mov.l r0,@(4,r15) */
    wr32(sp + 4u, first);

    /* bsr 0x8c01ca2c, delay slot: mov.l @r15,r4 */
    args.r[0] = rd32(sp);
    second = tc_call(0x8c01ca2cu, &args);

    /* mov r0,r4 ; tst r4,r4 ; bf */
    if (second == 0u) {
        /* add #8,r15 ; lds.l @r15+,PR ; rts ; mov #0,r0 */
        return 0u;
    }

    /* mov.l 0x8c067c64,r3 ; mov.l @(4,r15),r1 ; jsr @r3 ; delay slot: mov r4,r0 */
    args.r[0] = second;
    args.r[1] = rd32(sp + 4u);
    args.rlo[0] = second;
    args.rlo[1] = args.r[1];
    args.rlo[2] = 0u;
    args.rlo[3] = 0x8c067c64u;
    /* add #8,r15 ; lds.l @r15+,PR ; rts follow the call; the callee's r0 is the return value */
    return tc_call(0x8c067c64u, &args);
}
