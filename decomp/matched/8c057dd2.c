#include "tc_rt.h"

/* Sets the argument registers r4..r7, the stack words s0..s7 (@(0,r15)..@(28,r15) at the call) and clears the FPU
 * argument registers, which this function's calls never use. */
static void call_args(TcArgs *args, u32 r4, u32 r5, u32 r6, u32 r7, u32 r15)
{
    u32 i;

    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = r6;
    args->r[3] = r7;
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(r15 + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        args->rlo[i] = 0;
    }
}

s32 fn_8c057dd2(s32 param_1)
{
    TcArgs a;
    u32 r15 = 0x8cffe000u;
    u32 r13 = (u32)param_1;
    u32 r12 = 0;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;

    /* mov.l r13,@-r15; mov.l r12,@-r15; sts.l PR,@-r15 (PR is not runtime state, so its slot is not written);
     * add #-0xc,r15 */
    wr32(r15 - 4u, sh4_r(13));
    wr32(r15 - 8u, sh4_r(12));
    r15 -= 24u;

    call_args(&a, (u32)param_1, 0, 0, 0, r15);
    r0 = tc_call(rd32(0x8c0fc468u), &a);
    if (r0 == 0) {
        return 0;
    }

    if (r13 == 0) {
        /* LAB_8c057df2 */
        wr32(r15 + 8u, r12);
        wr32(r15 + 4u, 10000u);
        wr32(r15 + 0u, 10000u);
        call_args(&a, 0x3cu, 0, 0, 0, r15);
        r13 = tc_call(0x8c04f0ccu, &a);
        if (r13 == 0) {
            return 0;
        }

        call_args(&a, r13, 0x3cu, 0, 0, r15);
        tc_call(0x8c04eed8u, &a);

        if (rd32(0x8c0a7788u) == 2) {
            /* LAB_8c057e1a */
            r3 = rd32(r15 + 8u);
            r15 -= 4u;
            wr32(r15, r3);
            r6 = rd32(r15 + 4u);
            r7 = rd32(r15 + 8u);
            call_args(&a, r13, 0, r6, r7, r15);
            r4 = tc_call(0x8c058cbeu, &a);
            r15 += 4u;
        } else {
            /* LAB_8c057e30 */
            r4 = r12;
        }

        if (r4 == 0) {
            /* LAB_8c057e36 */
            call_args(&a, r13, 0, 0, 0, r15);
            tc_call(0x8c04f102u, &a);
            return 0;
        }

        /* LAB_8c057e74 */
        wr32(0x8c0fcefcu, 1u);
    } else {
        /* LAB_8c057dec */
        wr32(0x8c0fcefcu, r12);
    }

    /* LAB_8c057e7a */
    r1 = rd32(0x8c1128a8u);
    wr32(r1, sh4_r(14));

    r5 = 0x03ffffffu;
    r4 = 0xfc000000u;

    r7 = rd32(0x8c0fce60u) + 8u;
    r2 = rd32(0x8c0fce08u);
    r3 = rd32(r7);
    wr32(r7, (r3 & r4) | (r2 & r5));

    r7 = rd32(0x8c0fce60u);
    r2 = rd32(0x8c0fce04u);
    r3 = rd32(r7);
    wr32(r7, (r3 & r4) | (r2 & r5));

    r7 = rd32(0x8c0fce60u) + 0x10u;
    r2 = rd32(0x8c0fce0cu);
    r3 = rd32(r7);
    wr32(r7, (r3 & r4) | (r2 & r5));

    r2 = rd32(0x8c0a77f0u);
    r0 = rd32(r2 + 0x34u);
    if (r0 != 0) {
        r7 = rd32(0x8c0fce60u) + 4u;
        r0 = rd32(0x8c0fce10u) & r5;
        r2 = rd32(r7) & r4;
        wr32(r7, r2 | r0);
    }

    r3 = rd32(0x8c0a77f0u);
    r2 = rd32(r3 + 0x38u);
    if (r2 != 0) {
        r6 = rd32(0x8c0fce60u) + 0xcu;
        r2 = rd32(0x8c0fce14u);
        r3 = rd32(r6);
        r5 &= r2;
        r4 = (r4 & r3) | r5;
        wr32(r6, r4);
    }

    call_args(&a, 0x8c0fce60u, 0, 0, 0, r15);
    tc_call(0x8c06c444u, &a);

    call_args(&a, r13 + 8u, 1, 0, 0, r15);
    r0 = tc_call(0x8c06ccc4u, &a);
    wr32(0x8c0fcf00u, r0);

    call_args(&a, 0x8c0a79d4u, 0, 0, 0, r15);
    tc_call(0x8c06ca60u, &a);

    wr32(0x8c0fcef8u, r13);
    return (s32)r13;
}
