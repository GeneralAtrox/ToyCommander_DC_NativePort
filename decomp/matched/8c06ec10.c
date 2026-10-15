#include "tc_rt.h"

u32 fn_8c06ec10(u32 param_1, s32 param_2, s32 param_3)
{
    /* r15 at entry is 0x8cffe000; after the pushes and add #-8 it is 0x8cffdfec.
     * [sp+0] holds param_3 (r6), [sp+4] holds param_2 (r5). */
    u32 sp = 0x8cffdfecu;
    TcArgs args = {0};
    u32 r0;
    u32 r2;
    u32 r3;
    u32 product;

    wr32(sp + 4, (u32)param_2);   /* mov.l r5,@(0x4,r15) */
    wr32(sp, (u32)param_3);       /* delay slot of bt/s: mov.l r6,@r15 */

    if (param_1 == 0) {
        return 0;                 /* LAB_8c06ec4a */
    }

    wr32(param_1 + 8, 0);         /* mov.l r12,@(0x8,r13), r12 = 0 */
    r3 = rd32(sp);                /* mov.l @r15,r3 */
    r2 = rd32(sp + 4);            /* mov.l @(0x4,r15),r2 */
    product = r2 * r3;            /* mul.l r3,r2 (low 32 bits); MACL */

    args.r[0] = product;          /* delay slot: sts MACL,r4 */
    r0 = tc_call(0x8c04f0ccu, &args);  /* jsr @r1 */

    r3 = r0;                      /* mov r0,r3 */
    wr32(param_1 + 12, r0);       /* delay slot of bt/s: mov.l r0,@(0xc,r13) */

    if (r3 != 0) {
        /* LAB_8c06ec3a */
        r3 = rd32(sp + 4);
        wr32(param_1 + 4, r3);
        r2 = rd32(sp);
        wr32(param_1, r2);
        return 1;                 /* bra 0x8c06ec4c; mov #1,r0 */
    }

    /* LAB_8c06ec46 */
    wr32(param_1 + 4, 0);
    wr32(param_1, 0);
    return 0;
}
