#include "tc_rt.h"

/* Calls 0x8c068140 (fr4 in, fr0 out). sp is r15 at the call, for the stack words. */
static f32 call_8c068140(u32 sp, u32 r4, u32 r5, f32 fr4, f32 fr5)
{
    TcArgs args = {0};
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    return tc_callf(0x8c068140, &args);
}

void fn_8c052426(u32 param_r4, f32 param_fr4)
{
    /* r15 is 0x8cffe000 at entry; the prologue pushes r12 and PR and then does add #-0xc. */
    u32 sp = 0x8cffe000u - 0x14u;
    u32 r12 = param_r4;
    u32 r1 = rd32(r12);
    u32 r4;
    u32 r5;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 first;
    f32 second;

    if (r1 == 0) {
        fr4 = 0.0f;
        wrf32(sp + 8, 0.0f);
        fr3 = rdf32(sp + 8);
        wrf32(r12 + 0x1c, fr3);
        wrf32(r12 + 0x20, fr4);
        return;
    }

    r5 = r12 + 4;
    r4 = r12 + 0xc;
    fr5 = rdf32(r1 + 0x28);
    fr2 = rdf32(r4);
    r4 += 4;
    fr3 = rdf32(r5);
    r5 += 4;
    fr2 = fr2 - fr3;
    fr2 = fr2 * fr5;
    fr2 = fr2 * param_fr4;
    wrf32(sp + 4, fr2);

    fr5 = rdf32(r1 + 0x2c);
    fr2 = rdf32(r4);
    fr3 = rdf32(r5);
    fr2 = fr2 - fr3;
    fr2 = fr2 * param_fr4;
    fr2 = fr2 * fr5;
    wrf32(sp, fr2);

    fr3 = rdf32(0x8c0524d4u);
    fr4 = rdf32(sp + 4);
    fr4 = fr4 + fr3;
    first = call_8c068140(sp, r4, r5, fr4, fr5);
    wrf32(sp + 8, first);

    fr4 = rdf32(sp);
    fr3 = rdf32(0x8c0524d4u);
    fr4 = fr4 + fr3;
    second = call_8c068140(sp, r4, r5, fr4, fr5);
    fr4 = second;

    fr3 = rdf32(sp + 8);
    wrf32(r12 + 0x1c, fr3);
    wrf32(r12 + 0x20, fr4);
}
