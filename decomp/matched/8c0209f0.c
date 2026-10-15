#include "tc_rt.h"

void fn_8c0209f0(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 r3;
    u32 r13;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    /* 8c0209f6..8c020a00: r4 == 0 leaves straight away */
    r4 = (u32)param_1;
    if (r4 == 0u) {
        return;
    }

    /* 8c0209fc..8c020a06: r4 == -1 is replaced by the global at 0x8c0a72bc */
    if (r4 == 0xFFFFFFFFu) {
        r4 = rd32(0x8c0a72bcu);
    }

    /* 8c020a08..8c020a1c: walk the table chain, X = table[(r4 - 1) * 4] */
    r3 = rd32(0x8c0c78a0u);
    r3 = rd32(r3 + 456u);
    r4 = rd32(r3 + ((r4 - 1u) << 2));

    /* 8c020a1a..8c020a20: Z = *(*(X + 256)); bail out unless Z >= 9 (signed) */
    r3 = rd32(r4 + 256u);
    r3 = rd32(r3);
    if ((s32)r3 < 9) {
        return;
    }

    /* 8c020a22..8c020a2a: r13 = *(X + 268); skip the call when param_2 == 0 */
    r13 = rd32(r4 + 268u);
    r3 = rd32(r13 + 336u);
    if (param_2 != 0 && r3 == 0u) {
        /* 8c020a34..8c020a3a: fn_8c041cfe(X, 0x40000007, 0) */
        args.r[0] = r4;
        args.r[1] = 0x40000007u;
        args.r[2] = 0u;
        tc_call(0x8c041cfeu, &args);
    }

    /* 8c020a3c..8c020a40: *(r13 + 336) = param_2 */
    wr32(r13 + 336u, (u32)param_2);
}
