#include "tc_rt.h"

static u32 call_args(u32 target, u32 r4, u32 r5)
{
    TcArgs args = { { r4, r5, 0u, 0u }, { 0.0f } };
    return tc_call(target, &args);
}

static u32 call_args_s0(u32 target, u32 r4, u32 r5, u32 s0)
{
    TcArgs args = { { r4, r5, 0u, 0u }, { 0.0f }, { s0, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    return tc_call(target, &args);
}

u32 fn_8c027c38(void)
{
    u32 p;
    u32 v;
    u32 r4;
    u32 r8;

    wr32(0x8c0c78a0, 0x8c0c763c);
    wr32(0x8c0c73d4, 0x8c0c763c + 0x1b0);
    p = rd32(0x8c0c78a0);
    wr32(0x8c0fc3c8, rd32(p));
    wr32(0x8c0fc3cc, rd32(p + 0x4));
    wr32(0x8c0fc3d0, rd32(p + 0x8));
    call_args(0x8c014390, 0, 0);
    call_args(0x8c026c64, 0, 0);
    r4 = call_args(0x8c041156, 0x004f5880, 0);
    if (r4 == 0) {
        call_args_s0(0x8c0163e6, 0x8c09f8f4, 0x8d, 0x8c09f900);
        return 0;
    }
    wr32(0x8c0a4128, rd32(0x8c0a4128) + r4);
    if (call_args(0x8c0268a2, 0x8c09f92c, 1) == 0) {
        return 0;
    }
    wr32(0x8c0d21c8, 0x8c09f938);
    call_args(0x8c016482, 0, 0);
    p = rd32(0x8c0c78a0);
    v = rd32(p + 0xac);
    wr32(p + 0xb4, v);
    wr32(p + 0xb8, v);
    p = rd32(0x8c0c78a0);
    v = rd32(p + 0xac);
    wr32(0x8c0fcfe0, v);
    wr32(0x8c0fcfdc, v);
    r8 = rd32(0x8c0c78a0) + 0xdc;
    wr32(r8, call_args(0x8c0269d2, 0, 0));
    call_args(0x8c027b0c, 0, 0);
    call_args(0x8c0431de, 0, 0);
    wr32(0x8c0a4110, (rd32(0x8c0a4110) | 0x2) & 0xffffffbf);
    return 1;
}
