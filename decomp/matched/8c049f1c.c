#include "tc_rt.h"

/* r15 is 0x8cffe000 at entry. The original pushes r13, r12 and PR, then subtracts 8 more,
 * so its two locals are at sp (local_14, the pointer passed to the callee) and sp + 4 (local_10). */
s32 fn_8c049f1c(u32 param_1, s32 param_2)
{
    u32 sp = 0x8cffe000u - 20u;
    u32 r12;
    s32 r13;
    s32 r5;
    u32 r4;
    u32 r3;
    u32 r2;
    TcArgs args = {0};

    wr32(sp + 4u, (u32)param_2);                 /* mov.l r5,@(0x4,r15) */
    r12 = param_1;                               /* mov r4,r12 */
    r13 = (s32)rd32(r12);                        /* mov.l @r12+,r13 */
    r12 += 4u;

    r3 = (u32)r13 * 24u;                         /* shll, add, shll2, shll: 24 * n */
    wr32(sp, r3);                                /* mov.l r3,@r15 */
    r3 += 4u;
    r2 = rd32(sp + 4u);
    r2 -= r3;
    wr32(sp + 4u, r2);                           /* mov.l r2,@(0x4,r15) */
    r3 = rd32(sp);
    r3 += r12;
    wr32(sp, r3);                                /* mov.l r3,@r15 */

    args.r[0] = sp;                              /* mov r15,r4 (delay slot of bsr) */
    args.r[1] = sp + 4u;                         /* mov r15,r5 earlier */
    args.r[2] = 0u;                              /* mov #0x0,r6 */
    tc_call(0x8c049ec6u, &args);                 /* bsr 0x8c049ec6 */

    r2 = rd32(sp + 4u);
    if (r2 == 0u) {
        return 0;
    }

    r5 = r13;
    if (r5 > 0) {
        r4 = r12;
        do {
            r2 = rd32(sp);
            r5 -= 1;
            r3 = rd32(r4 + 0x14u);
            r2 += r3;
            wr32(r4 + 0x14u, r2);
            r4 += 0x18u;
        } while (r5 > 0);
    }
    return r13;
}
