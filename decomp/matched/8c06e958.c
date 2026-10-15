#include "tc_rt.h"

s32 fn_8c06e958(u32 param_1, u32 param_2)
{
    u32 r12 = param_1;
    u32 r13;
    u32 r0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};

    /* mov.l r5,@r15 : spill of param_2 at the new stack pointer 0x8cffdff0 */
    wr32(0x8cffdff0u, param_2);

    /* mov.l @(8,r12),r3 ; tst r3,r3 ; bt -> return 0 */
    if (rd32(r12 + 8u) == 0u) {
        return 0;
    }

    /* mov.l @r12,r13 ; tst r13,r13 ; bt -> return 0 */
    r13 = rd32(r12);
    if (r13 == 0u) {
        return 0;
    }

    for (;;) {
        /* mov.l @r15,r5 (= param_2) ; mov r13,r4 ; mov.l @(8,r12),r2 ; jsr @r2 ; add #0x10,r4 */
        a.r[0] = r13 + 16u;
        a.r[1] = param_2;
        r0 = tc_call(rd32(r12 + 8u), &a);

        /* tst r0,r0 ; bf -> advance ; otherwise return r13 */
        if (r0 == 0u) {
            return (s32)r13;
        }

        /* mov.l @r13,r13 ; tst r13,r13 ; bf -> loop */
        r13 = rd32(r13);
        if (r13 == 0u) {
            return 0;
        }
    }
}
