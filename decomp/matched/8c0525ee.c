#include "tc_rt.h"

void fn_8c0525ee(u32 param_1, u32 param_2, u32 param_r4, u32 param_r5)
{
    TcArgs args = {0};
    u32 r15 = 0x8cffe000u;
    u32 r4;
    u32 i;
    u32 r3;
    f32 fr3;

    /* sts.l PR,@-r15 is not written: PR is the caller's return address, which is not an input here. */
    r15 = r15 - 8u;                 /* add #-0x8,r15 */
    wr32(r15 + 4u, param_1);        /* mov.l r6,@(0x4,r15) */
    wr32(r15, param_2);             /* _mov.l r7,@r15 (delay slot of bsr, runs first) */

    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_1;
    args.r[3] = param_2;
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(r15 + 4u * i);
    }
    r4 = tc_call(0x8c0525bau, &args);   /* bsr 0x8c0525ba */
    /* mov r0,r4 : r4 = return value */

    if (r4 != 0u) {                 /* tst r4,r4 ; bt 0x8c05261a */
        r3 = rd32(r15 + 4u);        /* mov.l @(0x4,r15),r3 */
        if (r3 != 0u) {             /* tst r3,r3 ; bt 0x8c05260c */
            fr3 = rdf32(r4 + 0x1cu);    /* fmov.s @(r0,r4),fr3 with r0 = 0x1c */
            wrf32(r3, fr3);             /* fmov.s fr3,@r3 */
        }
        r3 = rd32(r15);             /* mov.l @r15,r3 */
        if (r3 != 0u) {             /* tst r3,r3 ; bt 0x8c05261a */
            fr3 = rdf32(r4 + 0x20u);    /* fmov.s @(r0,r4),fr3 with r0 = 0x20 */
            wrf32(r3, fr3);             /* fmov.s fr3,@r3 */
        }
    }
    /* add #0x8,r15 ; lds.l @r15+,PR ; rts : frame is discarded, nothing else to do */
}
