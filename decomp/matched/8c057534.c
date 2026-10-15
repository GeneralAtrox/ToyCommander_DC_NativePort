#include "tc_rt.h"

u32 fn_8c057534(s32 param_1)
{
    TcArgs args;
    u32 frame;
    u32 target;
    u32 i;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    s32 fpul;

    /* r15 is 0x8cffe000 at entry; sts.l PR,@-r15 and add #-4,r15 leave it at 0x8cffdff8.
     * The delay slot stores param_1 before the branch, on both paths. */
    frame = 0x8cffdff8u;
    wr32(frame, (u32)param_1);
    if (param_1 == 0) {
        return 0;
    }

    fr4 = 1.0f;
    fr4 = -fr4;
    fr7 = rdf32(0x8c0fc434u);
    fr7 = fr7 + fr4;
    fr6 = rdf32(0x8c0fc430u);
    fr6 = fr6 + fr4;
    fr4 = 0.0f;
    fr3 = fr7;
    fpul = sh4_ftrc(fr3);
    fr5 = fr4;
    args.r[3] = (u32)fpul;

    wrf32(0x8c110dfcu, fr5);
    wrf32(0x8c110e00u, fr5);
    wrf32(0x8c110e04u, fr6);
    wrf32(0x8c110e08u, fr7);

    fr3 = rdf32(0x8c110e04u);
    fpul = sh4_ftrc(fr3);
    target = rd32(0x8c110df8u);
    fr3 = rdf32(0x8c110e00u);
    args.r[2] = (u32)fpul;
    fpul = sh4_ftrc(fr3);
    fr3 = rdf32(0x8c110dfcu);
    args.r[1] = (u32)fpul;
    fpul = sh4_ftrc(fr3);
    args.r[0] = (u32)fpul;

    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(frame + 4u * i);
    }
    tc_call(target, &args);

    wr32(0x8c0fce80u, rd32(frame));

    /* Tail call: the delay slot of bra pops the saved PR, so r15 is 0x8cffe000 at the branch. */
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    return tc_call(0x8c057514u, &args);
}
