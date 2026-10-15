#include "tc_rt.h"

static u32 call_r4(u32 target, u32 arg)
{
    TcArgs args = { { arg, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(target, &args);
}

s32 fn_8c066c10(void)
{
    u32 base = 0x8c0a88bcu;
    u32 target = 0x8c0bae40u;
    u32 count = 0u;

    if (call_r4(target, 1u) != 0u) {
        wr32(base + 0x00u, 1u);
        count++;
    } else if (call_r4(target, 2u) != 0u) {
        wr32(base + 0x00u, 2u);
        count++;
    } else {
        wr32(base + 0x00u, 0xffffffffu);
    }

    if (call_r4(target, 7u) != 0u) {
        wr32(base + 0x18u, 7u);
        count++;
    } else if (call_r4(target, 8u) != 0u) {
        wr32(base + 0x18u, 8u);
        count++;
    } else {
        wr32(base + 0x18u, 0xffffffffu);
    }

    if (call_r4(target, 0x0du) != 0u) {
        wr32(base + 0x30u, 0x0du);
        count++;
    } else if (call_r4(target, 0x0eu) != 0u) {
        wr32(base + 0x30u, 0x0eu);
        count++;
    } else {
        wr32(base + 0x30u, 0xffffffffu);
    }

    if (call_r4(target, 0x13u) != 0u) {
        wr32(base + 0x48u, 0x13u);
        count++;
    } else if (call_r4(target, 0x14u) != 0u) {
        wr32(base + 0x48u, 0x14u);
        count++;
    } else {
        wr32(base + 0x48u, 0xffffffffu);
    }

    return (s32)count;
}
