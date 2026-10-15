#include "tc_rt.h"

void fn_8c01134c(u32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r6;
    u32 r7;
    u32 r13;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    r7 = rd32(0x8c011478u);
    r2 = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(0x8c01147cu);
    r13 = rd32(r3);
    if (r2 == 0) {
        r0 = (u32)(s32)(s16)rd16(0x8c01146eu);
    } else {
        r0 = (u32)rd16(r7);
    }
    r2 = rd32(0x8c011480u);
    args.r[0] = param_2;
    args.r[1] = param_3;
    args.r[2] = 0u;
    args.r[3] = r7;
    args.rlo[0] = r0;
    args.rlo[1] = r13;
    args.rlo[2] = r2;
    args.rlo[3] = r3;
    r0 = tc_call(r2, &args);

    r6 = 15u;
    fr2 = rdf32(param_3);
    r3 = 3u;
    r6 &= r0;
    r3 &= r6;
    fr3 = (f32)(s32)r3;
    r6 = (u32)((s32)r6 >> 2);
    fr4 = rdf32(0x8c011484u);
    fr0 = fr4;
    r0 = 4u;
    fr5 = fr3;
    fr3 = (f32)(s32)r6;
    fr6 = fr3;
    fr5 = fr5 * fr4;
    fr6 = fr6 * fr4;
    fr5 = fr0 * fr2 + fr5;
    wrf32(param_2, fr5);
    fr3 = rdf32(param_3 + r0);
    fr6 = fr0 * fr3 + fr6;
    wrf32(param_2 + r0, fr6);
}
