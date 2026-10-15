#include "tc_rt.h"

f32 fn_8c074f18(s32 param_r4, s32 param_r5, s32 param_r6, f32 param_fr4)
{
    /* r15 after sts.l PR,@-r15 and add #-0x10,r15 */
    const u32 sp = 0x8cffdfecu;
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 r1;
    u32 r2;
    u32 r3;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    wr32(sp + 0, (u32)param_r4);
    wr32(sp + 4, (u32)param_r5);
    wr32(sp + 8, (u32)param_r6);
    wrf32(sp + 12, param_fr4);

    args.r[0] = rd32(sp + 0);
    args.r[1] = rd32(sp + 4);
    args.r[2] = rd32(sp + 8);
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    (void)tc_call(0x8c074e84u, &args);

    r3 = rd32(sp + 4);
    r1 = rd32(sp + 8);
    fr4 = rdf32(r3 + 0x20u);
    fr3 = rdf32(r1 + 0x20u);
    fr0 = rdf32(sp + 12);
    fr3 = fr3 - fr4;
    fr2 = fr4;
    r2 = rd32(sp + 0);
    fr2 = fr0 * fr3 + fr2;
    wrf32(r2 + 0x20u, fr2);
    return fr0;
}
