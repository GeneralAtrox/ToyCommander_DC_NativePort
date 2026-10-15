#include "tc_rt.h"

u32 fn_8c05d678(s32 param_3, u32 param_4, u32 param_5)
{
    TcArgs args;
    u32 frame;
    u32 p;
    u32 r0;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* locals spilled at the frame: @(8,r15) = r6, @(4,r15) = r5, @r15 = fn pointer */
    frame = 0x8cffdfecu;
    wr32(frame + 8, param_5);
    wr32(frame + 4, param_4);
    wr32(frame, 0x8c05e650u);

    /* call 8c05e650(param_3, param_5, param_4) */
    args.r[0] = (u32)param_3;
    args.r[1] = param_5;
    args.r[2] = param_4;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0x8c05e650u;
    args.s[1] = param_4;
    args.s[2] = param_5;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    args.rlo[0] = 0;
    args.rlo[1] = 0;
    args.rlo[2] = 0;
    args.rlo[3] = 0;
    r0 = tc_call(0x8c05e650u, &args);

    if (r0 == 0) {
        return 0;
    }

    /* negate the three floats at param_3+12, +16, +20 */
    p = (u32)param_3;
    fr6 = rdf32(p + 12);
    fr5 = rdf32(p + 16);
    fr7 = rdf32(p + 20);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = fr7;
    fr4 = -fr4;
    wrf32(p + 20, fr4);
    wrf32(p + 16, fr5);
    wrf32(p + 12, fr6);
    return 1;
}
