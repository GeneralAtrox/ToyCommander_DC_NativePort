#include "tc_rt.h"

/* Body at 8c0157ce: reached by the bra at 8c015906 from fn_8c0158ba.
 * Entered with the original r4/r5/r6/fr4/fr5 and the fr6 computed by the caller. */
static u32 blk_8c0157ce(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs args = {{0}, {0}};
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 slot8;

    if (param_r5 == 0) {
        return 0;
    }
    args.r[0] = (u32)param_r5;
    fr0 = tc_callf(0x8c014e18, &args);
    slot8 = fr0;
    args.r[0] = (u32)param_r5;
    fr0 = tc_callf(0x8c014e28, &args);
    fr4 = fr0;
    fr5 = rdf32(0x8c015a70);
    fr3 = slot8;
    fr2 = param_fr4;
    fr3 = fr3 * fr5;
    fr2 = fr2 - fr3;
    fr3 = slot8;
    fr6 = fr2;
    fr6 = fr6 + fr3;
    fr3 = fr4;
    fr3 = fr3 * fr5;
    fr1 = param_fr5;
    fr1 = fr1 - fr3;
    fr7 = fr1;
    fr7 = fr7 + fr4;
    fr4 = fr2;
    fr8 = param_fr6;
    fr5 = fr1;
    args.r[0] = param_r4;
    args.r[1] = (u32)param_r5;
    args.r[2] = param_r6;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    tc_call(0x8c0150b4, &args);
    return 1;
}

u32 fn_8c0158ba(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {{0}, {0}};
    u32 r0;
    f32 fr3;
    f32 fr6;

    if (param_r5 == 0) {
        return 0;
    }
    args.r[0] = (u32)param_r5;
    r0 = tc_call(0x8c014e38, &args);
    if (r0 == 0) {
        fr6 = rdf32(0x8c0a77a0);
    } else {
        fr6 = rdf32(0x8c0a77a4);
    }
    fr3 = rdf32(0x8c015a7c);
    fr6 = fr6 - fr3;
    return blk_8c0157ce(param_r4, param_r5, param_r6, param_fr4, param_fr5, fr6);
}
