#include "tc_rt.h"

void fn_8c0284b0(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;

    (void)tc_call(0x8c027ef4u, &args);

    r1 = 0x8c0a5e68u;
    r2 = 0x8c0d220cu;
    r3 = rd32(r1);
    wr32(r2, r3);

    r3 = 0x8c0a5e6cu;
    r2 = 0x8c0d2210u;
    r0 = rd32(r3);
    wr32(r2, r0);

    r3 = 0x8c0d2214u;
    r0 = 0x8c0a5e70u;
    r1 = rd32(r0);
    wr32(r3, r1);

    r1 = 0x8c0a5e74u;
    r3 = 0x8c0d2218u;
    r2 = rd32(r1);
    wr32(r3, r2);
}
