#include "tc_rt.h"

void fn_8c07c964(s32 param_1, f32 param_fr4, f32 param_fr5)
{
    u32 r13;
    u32 sp;
    u32 r4;
    u32 r5;
    u32 r2;
    u32 target;
    f32 fr2;
    f32 fr3;
    TcArgs args = {0};
    TcArgs args2 = {0};

    /* r13 = r4 (guest pointer to the object). sp = r15 after the prologue:
       entry r15 0x8cffe000, minus 4 (r13), minus 4 (PR), minus 8 (frame). */
    r13 = (u32)param_1;
    sp = 0x8cffdff0u;

    /* local[0] = *(r13+0x3c); local[1] = *(r13+0x40) */
    fr3 = rdf32(r13 + 0x3cu);
    wrf32(sp, fr3);
    fr3 = rdf32(r13 + 0x40u);
    wrf32(sp + 4u, fr3);

    /* jsr 0x8c07a5e4 (r4 = r13, fr4/fr5 untouched) */
    args.r[0] = r13;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    (void)tc_callf(0x8c07a5e4u, &args);

    /* if (*(r13+0x3c) == local[0]) { if (*(r13+0x40) == local[1]) return; } */
    fr2 = rdf32(sp);
    fr3 = rdf32(r13 + 0x3cu);
    if (fr3 == fr2) {
        fr3 = rdf32(r13 + 0x40u);
        fr2 = rdf32(sp + 4u);
        if (fr3 == fr2) {
            return;
        }
    }

    /* LAB_8c07c996 */
    wr32(0x8c1128ccu, 1u);
    fr3 = rdf32(sp);
    fr2 = rdf32(r13 + 0x3cu);
    fr2 = fr2 - fr3;
    wrf32(sp, fr2);
    fr3 = rdf32(sp + 4u);
    fr2 = rdf32(r13 + 0x40u);
    fr2 = fr2 - fr3;
    wrf32(sp + 4u, fr2);

    r5 = rd32(r13 + 4u);
    r4 = rd32(r13 + 0x20u);
    if ((s32)r5 > 0) {
        do {
            fr2 = rdf32(r4);
            fr3 = rdf32(sp);
            fr2 = fr2 + fr3;
            r5 = r5 - 1u;
            wrf32(r4, fr2);
            fr2 = rdf32(r4 + 4u);
            fr3 = rdf32(sp + 4u);
            fr2 = fr2 + fr3;
            wrf32(r4 + 4u, fr2);
            fr2 = rdf32(r4 + 8u);
            fr3 = rdf32(sp);
            fr2 = fr2 + fr3;
            wrf32(r4 + 8u, fr2);
            fr2 = rdf32(r4 + 0xcu);
            fr3 = rdf32(sp + 4u);
            fr2 = fr2 + fr3;
            wrf32(r4 + 0xcu, fr2);
            r4 = r4 + 0x54u;
        } while ((s32)r5 > 0);
    }

    /* LAB_8c07c9f2 */
    r2 = rd32(r13 + 0x60u);
    if ((r2 & 1u) != 0u) {
        /* jsr 0x8c059f48 (r4 = r13; r5, r6 as the original leaves them) */
        args2.r[0] = r13;
        args2.r[1] = r5;
        args2.r[2] = 1u;
        (void)tc_call(0x8c059f48u, &args2);
    }

    /* LAB_8c07ca00 */
    target = rd32(r13 + 0x74u);
    if (target == 0u) {
        return;
    }
    /* jmp @r3 with r4 = r13 (tail call) */
    args.r[0] = r13;
    args.r[1] = r5;
    args.r[2] = 1u;
    args.r[3] = 0u;
    (void)tc_call(target, &args);
    return;
}
