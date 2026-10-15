#include "tc_rt.h"

void fn_8c09780a(s32 param_1)
{
    u32 r14;
    u32 r15;
    u32 r3;
    TcArgs args;

    /* Entry values of the caller's r14 and PR are not visible through the runtime API. */
    u32 saved_r14 = 0u;
    u32 saved_pr = 0u;

    r15 = 0x8cffe000u;

    /* mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, saved_r14);

    /* mov r4,r14 */
    r14 = (u32)param_1;

    /* sts.l PR,@-r15 */
    r15 -= 4u;
    wr32(r15, saved_pr);

    /* mov.l @(0xc,r14),r3 ; tst r3,r3 ; bt 0x8c097820 */
    r3 = rd32(r14 + 0xcu);
    if (r3 != 0u) {
        /* delay slot: mov.l @(0xc,r14),r4 ; jsr @r3 (8c08e4ba) */
        args.r[0] = rd32(r14 + 0xcu);
        args.r[1] = 0u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        args.s[0] = 0u;
        args.s[1] = 0u;
        args.s[2] = 0u;
        args.s[3] = 0u;
        args.s[4] = 0u;
        args.s[5] = 0u;
        args.s[6] = 0u;
        args.s[7] = 0u;
        (void)tc_call(0x8c08e4bau, &args);

        /* mov #0x0,r2 ; mov.l r2,@(0xc,r14) */
        wr32(r14 + 0xcu, 0u);
    }

    /* LAB_8c097820: lds.l @r15+,PR ; r15 += 4 */
    (void)rd32(r15);
    r15 += 4u;

    /* delay slot of jmp: mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;

    /* jmp @r3 -> 0x8c097bb0 (tail call, no argument registers compared) */
    args.r[0] = r14;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    (void)tc_call(0x8c097bb0u, &args);
}
