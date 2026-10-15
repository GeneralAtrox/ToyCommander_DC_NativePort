#include "tc_rt.h"

u32 fn_8c015866(u32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {0};
    u32 r15 = 0x8cffe000u;
    u32 frame;
    u32 r0;
    f32 fr3;
    f32 fr6;

    /* mov.l r13,@-r15 */
    wr32(r15 - 0x4u, sh4_r(13));
    /* sts.l PR,@-r15 at r15 - 0x8: the return address is not readable through tc_rt.h */
    frame = r15 - 0x14u;
    /* mov.l r4,@r15; fmov fr4,@(4,r15); fmov fr5,@(8,r15) (delay slot, runs on both paths) */
    wr32(frame, param_r4);
    wrf32(frame + 0x4u, param_fr4);
    wrf32(frame + 0x8u, param_fr5);

    if (param_r5 == 0) {
        return 0;
    }

    args.r[0] = (u32)param_r5;
    r0 = tc_call(0x8c014e38u, &args);
    if (r0 == 0) {
        fr6 = rdf32(0x8c0a77a0u);
    } else {
        fr6 = rdf32(0x8c0a77a4u);
    }

    fr3 = rdf32(0x8c015a7cu);
    fr6 = fr6 - fr3;

    args.r[0] = param_r4;
    args.r[1] = (u32)param_r5;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = fr6;
    sh4_set_r(14, sh4_r(14));
    return tc_call(0x8c01575au, &args);
}
