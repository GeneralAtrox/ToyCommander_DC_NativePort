#include "tc_rt.h"

u32 fn_8c016c1c(s32 param_1, s32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 p = (u32)param_1;
    u32 q = (u32)param_2;
    u32 sp = 0x8cffdfe8u; /* frame base: stack top 0x8d000000 minus the 0x18-byte prologue frame */
    u32 a;
    u32 b;
    u32 c;
    u32 idx;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    a = rd32(p + 0x108);
    b = rd32(p + 0x10c);
    wr32(sp, b);
    idx = rd32(q + 0x220);
    if (idx < rd32(rd32(a + 0x34) + 0x40)) {
        c = rd32(a + 0x44) + idx * 0x30;
    } else {
        c = 0;
    }

    if (c != 0) {
        fr9 = rdf32(a + 0x24);
        fr7 = rdf32(c + 0x24);
        fr8 = rdf32(a + 0x28);
        fr6 = rdf32(c + 0x28);
        fr5 = rdf32(a + 0x2c);
        fr4 = rdf32(c + 0x2c);

        fr9 = fr9 + fr7;
        fr8 = fr8 + fr6;
        fr5 = fr5 + fr4;

        wrf32(q + 0x2c, fr5);
        wrf32(q + 0x28, fr8);

        fr4 = 0.0f;
        fr6 = 1.0f;
        fr5 = fr4;

        wrf32(q + 0x24, fr9);
        wrf32(sp + 12, fr6);
        wrf32(sp + 8, fr5);
        wrf32(sp + 4, fr5);

        args.r[0] = q;
        args.r[1] = sp + 4;
        args.r[2] = b + 0xd8;
        args.r[3] = c + 0x24;
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        args.fr[2] = fr6;
        args.fr[3] = fr7;
        args.fr[4] = fr8;
        args.fr[5] = fr9;
        tc_call(0x8c0623bc, &args);

        args.r[1] = q;
        tc_call(0x8c062e1e, &args);
    }

    return 1;
}
