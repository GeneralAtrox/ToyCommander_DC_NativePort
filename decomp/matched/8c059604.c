#include "tc_rt.h"

void fn_8c059604(s32 param_1)
{
    /* r15 is 0x8cffe000 at entry (context.md). After mov.l r13,@-r15; sts.l PR,@-r15; add #-0x10,r15
     * the frame base is 0x8cffe000 - 0x18. The caller's saved r13 and PR at the top of the frame
     * are not reachable from C, so those two stores are not reproduced. */
    u32 sp = 0x8cffe000u - 0x18u;
    u32 r13 = (u32)param_1;
    TcArgs args;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    u32 k;

    if (rd32(r13 + 0x568u) == 0u) {
        return;
    }

    /* mov r15,r3; add #4,r3; mov.l r3,@-r15 */
    wr32(sp - 4u, sp + 4u);
    /* mov r15,r2; add #0x10,r2; mov.l r2,@-r15 (r15 is already sp - 4 here) */
    wr32(sp - 8u, (sp - 4u) + 0x10u);

    /* r15 is now sp - 8 */
    args.r[0] = rd32(r13 + 0x550u);
    args.r[1] = 0x7000000du;
    args.r[2] = sp;
    args.r[3] = sp + 8u;
    for (k = 0u; k < 8u; k++) {
        args.s[k] = rd32(sp - 8u + 4u * k);
    }
    for (k = 0u; k < 8u; k++) {
        args.fr[k] = 0.0f;
    }
    (void)tc_call(0x8c0797deu, &args);

    /* add #8,r15: frame is back at sp */
    fr4 = rdf32(sp);
    fr3 = rdf32(0x8c0596d4u);
    fr5 = rdf32(sp + 4u);
    fr2 = rdf32(0x8c0596d8u);
    fr5 = fr5 + fr3;
    fr4 = fr4 + fr2;

    args.r[0] = rd32(r13 + 0x554u);
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    for (k = 0u; k < 8u; k++) {
        args.s[k] = rd32(sp + 4u * k);
    }
    for (k = 0u; k < 8u; k++) {
        args.fr[k] = 0.0f;
    }
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    (void)tc_call(0x8c07c964u, &args);
}
