#include "tc_rt.h"

void fn_8c025d20(s32 param_1, s32 param_2)
{
    u32 a = (u32)param_1;
    u32 b = (u32)param_2;
    u32 mode = rd32(b + 0x54);
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    f32 first;
    f32 second;
    s32 s0;
    s32 s1;
    u32 flags;

    if (mode == 0) {
        f32 fr7;
        f32 fr5;
        f32 fr4;

        wr32(a + 0x30, 1u);
        fr7 = -rdf32(a + 0x24);
        fr5 = -rdf32(a + 0x28);
        fr4 = -rdf32(a + 0x2c);
        wrf32(a + 0x2c, fr4);
        wrf32(a + 0x28, fr5);
        wrf32(a + 0x24, fr7);

        args.r[0] = a;
        args.r[1] = rd32(b + 0x0c);
        args.r[2] = rd32(b + 0x10);
        args.r[3] = rd32(b + 0x14);
        (void)tc_call(0x8c0624b6u, &args);
    } else if (mode == 1 || mode == 2) {
        wr32(a + 0x30, (mode == 1) ? 2u : 4u);
        args.fr[0] = rdf32(b + 0x68);
        args.fr[1] = rdf32(b + 0x6c);
        args.r[0] = a;
        (void)tc_call(0x8c053f06u, &args);
    } else if (mode == 3) {
        wr32(a + 0x30, 8u);
        args.r[0] = a;
        args.r[1] = rd32(b + 0x0c);
        args.r[2] = rd32(b + 0x10);
        args.r[3] = rd32(b + 0x14);
        (void)tc_call(0x8c0624b6u, &args);
        args.fr[0] = rdf32(b + 0x68);
        args.fr[1] = rdf32(b + 0x6c);
        args.r[0] = a;
        (void)tc_call(0x8c053f06u, &args);
        s0 = (s32)rd32(b + 0x70);
        args.r[0] = (u32)(s0 / 2);
        first = tc_callf(0x8c0611d0u, &args);
        s1 = (s32)rd32(b + 0x74);
        args.r[0] = (u32)(s1 / 2);
        second = tc_callf(0x8c0611d0u, &args);
        args.fr[0] = first;
        args.fr[1] = second;
        args.r[0] = a;
        (void)tc_call(0x8c053e9cu, &args);
    }

    flags = rd32(b + 0x58);
    if (flags == 0) {
        wr32(a + 0x30, rd32(a + 0x30) & 0x7fffffffu);
    } else {
        wr32(a + 0x30, rd32(a + 0x30) | 0x80000000u);
    }
}
