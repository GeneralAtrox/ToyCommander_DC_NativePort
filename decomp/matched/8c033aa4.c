#include "tc_rt.h"

void fn_8c033aa4(void)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    r4 = 0u;
    r0 = 0x13cu;

    r3 = rd32(0x8c0c78a0u);
    wr32(r3 + r0, r4);
    r0 += 4u;

    r3 = rd32(0x8c0c78a0u);
    wr32(r3 + r0, r4);
    r0 -= 0x10u;

    r3 = rd32(0x8c0c78a0u);
    wr32(r3 + r0, r4);
    r0 -= 4u;

    r3 = rd32(0x8c0c78a0u);
    r2 = r3;
    r1 = rd32(r2 + r0);
    r0 += 8u;
    wr32(r3 + r0, r1);
    r0 += 4u;

    r5 = rd32(0x8c0c78a0u);
    r3 = 0x1cu;
    r4 = rd32(0x8c0c78a0u);
    r2 = rd32(r5 + r0);
    r0 -= 0xcu;
    r4 = rd32(r4 + r0);
    r5 = r2 * r3;

    args.r[0] = r4;
    args.r[1] = r5;
    (void)tc_call(0x8c04eed8u, &args);
}
