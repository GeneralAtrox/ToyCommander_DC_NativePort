#include "tc_rt.h"

u32 fn_8c05d718(s32 param_3, u32 param_4, u32 param_5)
{
    /* r15 after the prologue: 0x8cffe000 - 0x14 */
    u32 sp = 0x8cffdfecu;
    u32 p = (u32)param_3;
    u32 r0;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    TcArgs args = {0};

    wr32(sp + 8u, param_5);
    wr32(sp + 4u, param_4);
    wr32(sp, 0x8c05eb9cu);

    args.r[0] = p;
    args.r[1] = param_5;
    args.r[2] = param_4;
    args.r[3] = 0;
    args.s[0] = 0x8c05eb9cu;
    args.s[1] = param_4;
    args.s[2] = param_5;
    r0 = tc_call(0x8c05eb9cu, &args);

    if (r0 == 0) {
        return 0;
    }

    fr6 = rdf32(p + 12u);
    fr5 = rdf32(p + 16u);
    fr7 = rdf32(p + 20u);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = fr7;
    fr4 = -fr4;
    wrf32(p + 20u, fr4);
    wrf32(p + 16u, fr5);
    wrf32(p + 12u, fr6);

    return 1;
}
