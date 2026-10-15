#include "tc_rt.h"

/* Reinterpret the bits of an FPU register argument (fr4..fr6) as f32. */
static f32 u32_bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.u = bits;
    return v.f;
}

void fn_8c052110(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    TcArgs args;
    f32 fr2;
    f32 fr3;
    u32 r3;

    wr32(param_4 + 0x00u, param_5);
    wr32(param_4 + 0x14u, param_1);
    wr32(param_4 + 0x18u, param_2);
    wr32(param_4 + 0x08u, param_3);
    wr32(param_4 + 0x04u, param_6);

    if (rd32(0x8c0a7788u) == 2) {
        args.r[0] = param_4;
        args.r[1] = param_5;
        args.r[2] = param_6;
        args.r[3] = 0;
        args.fr[0] = u32_bits_to_f32(param_1);
        args.fr[1] = u32_bits_to_f32(param_2);
        args.fr[2] = u32_bits_to_f32(param_3);
        tc_call(0x8c075344u, &args);
    }

    if (rd32(0x8c0a7788u) == 2) {
        fr3 = rdf32(0x8c0522bcu);
        fr2 = rdf32(param_4 + 0x0cu);
        fr2 = fr2 * fr3;
        r3 = (u32)sh4_ftrc(fr2);
        r3 = 0xff0fu - r3;
        wr32(param_4 + 0x10u, r3);
    }
}
