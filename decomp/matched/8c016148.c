#include "tc_rt.h"

void fn_8c016148(f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    /* r15 after sts.l PR,@-r15 (-4) and add #-0x28,r15 */
    u32 sp = 0x8cffe000u - 0x2cu;
    TcArgs a = {0};
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    s32 fpul;
    u32 r5;

    wrf32(sp + 0x4u, param_fr4);
    wrf32(sp + 0x0u, param_fr5);
    wrf32(sp + 0xcu, param_fr6);
    wrf32(sp + 0x8u, param_fr7);
    fr7 = rdf32(sp + 0xcu);
    fr6 = 1.0f;
    fr5 = 0.0f;
    fr4 = rdf32(0x8c0161f8u);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    fr0 = tc_callf(0x8c04f16cu, &a);

    fpul = sh4_ftrc(fr0);
    r5 = (u32)(s32)(s16)rd16(0x8c0161f4u);
    r5 = r5 + (0u - (u32)fpul);
    a.r[0] = sp + 0x20u;
    a.r[1] = r5;
    tc_call(0x8c014c98u, &a);

    fr5 = rdf32(sp + 0x8u);
    fr4 = 0.0f;
    a.r[0] = sp + 0x18u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    tc_call(0x8c014c8cu, &a);

    a.r[0] = sp + 0x10u;
    a.r[1] = sp + 0x20u;
    a.r[2] = sp + 0x18u;
    tc_call(0x8c014cf0u, &a);

    fr7 = rdf32(sp + 0x0u);
    fr3 = rdf32(sp + 0x14u);
    fr7 = fr7 + fr3;
    fr3 = rdf32(sp + 0x10u);
    fr5 = rdf32(sp + 0x0u);
    fr6 = rdf32(sp + 0x4u);
    fr6 = fr6 + fr3;
    fr4 = rdf32(sp + 0x4u);
    a.r[0] = 0xffffffffu;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    tc_call(0x8c054adcu, &a);
}
