#include "tc_rt.h"

void fn_8c03e8be(s32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 r13 = (u32)param_2;
    f32 fr5;
    f32 fr6;
    u32 s0;
    u32 t;
    u32 carry;
    s32 half;
    s32 fpul;
    u32 r1;
    f32 fr3;

    fr5 = rdf32(0x8c03e94c);
    fr6 = rdf32(0x8c03e950);

    s0 = rd32(r13 + 0x70);
    args.r[3] = rd32(r13 + 0x6c);
    args.r[2] = rd32(r13 + 0x68);
    args.r[1] = rd32(r13 + 0x64);
    args.fr[0] = rdf32(0x8c0a4120);
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.r[0] = r13 + 0xc;
    args.s[0] = s0;
    args.s[1] = param_3;
    (void)tc_call(0x8c061070, &args);

    fr3 = rdf32(r13 + 0x78);
    t = rd32(r13 + 0x6c);
    fpul = sh4_ftrc(fr3);
    carry = ((s32)t < 0) ? 1u : 0u;
    half = (s32)(t + carry) >> 1;
    r1 = rd32(r13 + 0x64);

    args.r[0] = r13 + 0x38;
    args.r[1] = (u32)half + r1 - 0x40u;
    args.r[2] = (u32)fpul;
    args.r[3] = 0x80u;
    args.fr[0] = rdf32(0x8c0a4120);
    args.fr[1] = 1.0f;
    args.fr[2] = fr6;
    args.s[0] = 0x80u;
    args.s[1] = param_3;
    (void)tc_call(0x8c061070, &args);
}
