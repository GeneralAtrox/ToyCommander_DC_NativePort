#include "tc_rt.h"

void fn_8c04f380(void)
{
    TcArgs args = {0};
    u32 ret;
    u32 prev;
    u32 d;
    u32 b;
    u32 diff;
    u32 e;

    /* jsr 0x8c0b497e (no register arguments) */
    ret = tc_call(0x8c0b497eu, &args);

    prev = rd32(0x8c0fc0e8u);
    wr32(0x8c0fc0e8u, ret);
    d = ret - prev;
    b = rd32(0x8c0fc0e0u) + d * 1000u;
    wr32(0x8c0fc0e0u, b);
    while (rd32(0x8c0fc0e0u) >= 781250u) {
        wr32(0x8c0fc0e0u, rd32(0x8c0fc0e0u) - 781250u);
        wr32(0x8c0a76c0u, rd32(0x8c0a76c0u) + 1u);
    }

    diff = rd32(0x8c0a76c0u) - rd32(0x8c0a76bcu);
    if (diff >= 1000u) {
        e = rd32(0x8c0a76d4u) * 1000u + (diff >> 1);
        args.rlo[0] = diff;
        args.rlo[1] = e;
        ret = tc_call(0x8c067d18u, &args);
        wr32(0x8c0a76d0u, ret);
        wr32(0x8c0a76d4u, 0u);
        args.rlo[0] = 1000u;
        args.rlo[1] = diff;
        ret = tc_call(0x8c067d18u, &args);
        wr32(0x8c0a76bcu, rd32(0x8c0a76bcu) + ret * 1000u);
    }

    if (rd32(0x8c0a76c0u) > rd32(0x8c0fc0dcu)) {
        wr32(0x8c0a76d8u, rd32(0x8c0a76d8u) ^ 1u);
        wr32(0x8c0fc0dcu, rd32(0x8c0a76dcu) + rd32(0x8c0a76c0u));
    }
}
