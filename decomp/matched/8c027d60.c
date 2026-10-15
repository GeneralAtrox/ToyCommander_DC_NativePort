#include "tc_rt.h"

void fn_8c027d60(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 sp = 0x8cffdff0u;
    f32 zero = 0.0f;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;

    r3 = 0x8c0c763c;
    r4 = 0x8c0c78a0;
    r2 = r3;
    r0 = 0x8c0fc3c8;
    wr32(r4, r3);
    r3 = 0x000001b0;
    r3 = r2 + r3;
    r2 = 0x8c0c73d4;
    wr32(r2, r3);
    r1 = rd32(r4);
    r3 = rd32(r1);
    r2 = rd32(r1 + 0x4);
    wr32(r0, r3);
    wr32(r0 + 0x4, r2);
    r3 = rd32(r1 + 0x8);
    wr32(r0 + 0x8, r3);

    (void)tc_call(0x8c043144, &args);
    (void)tc_call(0x8c036e62, &args);

    r4 = 0x8c0a4110;
    r0 = rd32(r4);
    if ((r0 & 0x8u) == 0 || (rd32(r4) & 0x10u) != 0) {
        wrf32(sp, zero);
        wrf32(sp + 0x8, zero);
        wrf32(sp + 0x4, zero);
        args.r[0] = sp;
        (void)tc_call(0x8c04bd8a, &args);
    }
}
