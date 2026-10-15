#include "tc_rt.h"

void fn_8c077446(s32 param_1, s32 param_2)
{
    /* Frame after mov.l r13,@-r15 / sts.l PR,@-r15 / add #-8,r15: r15 = 0x8cffe000 - 16 */
    u32 r15 = 0x8cffe000u - 16u;
    u32 r13;
    u32 r3;
    TcArgs args;

    /* mov.l r4,@r15 ; mov.l r5,@(4,r15) (delay slot of bf/s, runs unconditionally) */
    wr32(r15, (u32)param_1);
    wr32(r15 + 4u, (u32)param_2);

    /* cmp/pl r3 ; bf/s 0x8c07747e : skip the body when r5 <= 0 (signed) */
    if (param_2 > 0) {
        /* bsr 0x8c077a96 with r4 = [r15], r5 = 1, r6 = [r15+4] */
        args.r[0] = rd32(r15);
        args.r[1] = 1u;
        args.r[2] = rd32(r15 + 4u);
        args.r[3] = 0u;
        args.fr[0] = 0.0f; args.fr[1] = 0.0f; args.fr[2] = 0.0f; args.fr[3] = 0.0f;
        args.fr[4] = 0.0f; args.fr[5] = 0.0f; args.fr[6] = 0.0f; args.fr[7] = 0.0f;
        args.s[0] = 0u; args.s[1] = 0u; args.s[2] = 0u; args.s[3] = 0u;
        args.s[4] = 0u; args.s[5] = 0u; args.s[6] = 0u; args.s[7] = 0u;
        args.rlo[0] = 0u; args.rlo[1] = 0u; args.rlo[2] = 0u; args.rlo[3] = 0u;
        (void)tc_call(0x8c077a96u, &args);

        /* mov.l @r15,r13 ; mov.l @r2,r3 (r2 = 0x8c1128c8) ; cmp/eq r3,r13 ; bf */
        r13 = rd32(r15);
        r3 = rd32(0x8c1128c8u);
        if (r13 == r3) {
            /* jsr @r3 with r3 = 0x8c077da8, no arguments */
            args.r[0] = 0u;
            args.r[1] = 0u;
            args.r[2] = 0u;
            args.r[3] = 0u;
            args.fr[0] = 0.0f; args.fr[1] = 0.0f; args.fr[2] = 0.0f; args.fr[3] = 0.0f;
            args.fr[4] = 0.0f; args.fr[5] = 0.0f; args.fr[6] = 0.0f; args.fr[7] = 0.0f;
            args.s[0] = 0u; args.s[1] = 0u; args.s[2] = 0u; args.s[3] = 0u;
            args.s[4] = 0u; args.s[5] = 0u; args.s[6] = 0u; args.s[7] = 0u;
            args.rlo[0] = 0u; args.rlo[1] = 0u; args.rlo[2] = 0u; args.rlo[3] = 0u;
            (void)tc_call(0x8c077da8u, &args);
        }

        /* 0x8c07746e: *(r13 + 0x5c) |= 0x400 ; *(0x8c1128cc) = 1 */
        r3 = rd32(r13 + 0x5cu);
        r3 = r3 | 0x400u;
        wr32(r13 + 0x5cu, r3);
        wr32(0x8c1128ccu, 1u);
    }
}
