#include "tc_rt.h"

void fn_8c06327e(s32 param_1, u32 param_2, u32 param_r4)
{
    TcArgs args;
    u32 frame;
    u32 p1;
    f32 fr9;
    f32 fr8;
    f32 fr7;
    f32 fr6;
    f32 fr5;
    f32 fr4;

    p1 = (u32)param_1;
    frame = 0x8cffdfecu;

    /* Stack frame: param_1 at frame+0, three diffs at frame+4, +8, +12. */
    wr32(frame, p1);

    fr9 = rdf32(param_2);
    fr7 = rdf32(p1 + 0x24u);
    fr8 = rdf32(param_2 + 4u);
    fr6 = rdf32(p1 + 0x28u);
    fr5 = rdf32(param_2 + 8u);
    fr4 = rdf32(p1 + 0x2cu);

    fr9 = fr9 - fr7;
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;

    wrf32(frame + 12u, fr5);
    wrf32(frame + 8u, fr8);
    wrf32(frame + 4u, fr9);

    args.r[0] = param_r4;
    args.r[1] = p1;
    args.r[2] = frame + 4u;
    args.r[3] = p1 + 0x2cu;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = fr9;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    (void)tc_call(0x8c062d5au, &args);
}
