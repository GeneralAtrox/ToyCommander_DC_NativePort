#include "tc_rt.h"

void fn_8c09c4c6(u32 param_1)
{
    TcArgs args;
    u32 sp;
    u32 i;

    /* sts.l PR,@-r15 : PR is not readable here, stored as 0 */
    sp = 0x8cffe000u - 4u;
    wr32(sp, 0u);
    /* add #-0x4,r15 */
    sp = sp - 4u;
    /* mov.l r4,@r15 */
    wr32(sp, param_1);
    /* mov.l r3,@-r15 (r3 = 0) */
    sp = sp - 4u;
    wr32(sp, 0u);
    /* mov.l r3,@-r15 (r3 = 0) */
    sp = sp - 4u;
    wr32(sp, 0u);
    /* r6 = r7 = r3 = 0; r5 = @(8,r15) = param_1; r4 = r3 = 0 */
    args.r[0] = 0u;
    args.r[1] = rd32(sp + 8u);
    args.r[2] = 0u;
    args.r[3] = 0u;
    for (i = 0u; i < 4u; i++) {
        args.rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4u * i);
    }
    /* bsr 0x8c09c524 */
    (void)tc_call(0x8c09c524u, &args);
    /* add #0xc,r15 ; lds.l @r15+,PR ; rts */
}
