#include "tc_rt.h"

void fn_8c028660(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    TcArgs args;
    u32 off;
    u32 w0;
    u32 w1;
    u32 w2;

    args.r[0] = param_r4;
    args.r[1] = 0x100;
    args.r[2] = param_r6;
    args.r[3] = param_r7;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = param_fr6;
    args.fr[3] = param_fr7;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c04eed8, &args);

    for (off = 0; off < 0x30; off += 8) {
        w0 = rd32(param_r5 + off);
        w1 = rd32(param_r5 + off + 4);
        wr32(param_r4 + off, w0);
        wr32(param_r4 + off + 4, w1);
    }

    wr32(param_r4 + 0x30, param_r6);
    w0 = rd32(param_r7);
    w1 = rd32(param_r7 + 4);
    wr32(param_r4 + 0x34, w0);
    wr32(param_r4 + 0x38, w1);
    w2 = rd32(param_r7 + 8);
    wr32(param_r4 + 0x3c, w2);

    args.fr[0] = param_fr6;
    args.fr[1] = param_fr7;
    (void)tc_call(0x8c053e9c, &args);

    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    (void)tc_call(0x8c053f06, &args);
}
