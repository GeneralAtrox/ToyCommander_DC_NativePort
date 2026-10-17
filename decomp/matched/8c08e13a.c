#include "tc_rt.h"

s32 fn_8c08e13a(u32 param_1, u32 param_r5, u32 param_r6)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 base;
    u32 slot;
    s32 n;
    s32 i;
    u32 p;

    base = rd32(0x8c1146e0u);
    slot = base;
    if (param_1 == 0u) {
        return 0;
    }
    p = param_1;
    if (rd16(p + 2u) == 0u) {
        return 0;
    }
    n = (s32)rd32(0x8c1146e8u);
    i = 0;
    if (n > 0) {
        do {
            if (rd32(slot + 0x18u) == 0u) {
                break;
            }
            i = i + 1;
            slot = slot + 0x54u;
        } while (i < n);
    }
    if (i >= n) {
        return 0;
    }

    wr32(slot + 0x18u, (u32)rd16(p + 2u));
    wr32(slot + 0x20u, (u32)rd16(p + 0x12u));
    wr16(slot + 0x40u, rd16(p + 0u));
    wr16(slot + 0x42u, rd16(p + 2u));
    wr32(slot + 0x44u, rd32(p + 4u));
    wr32(slot + 0x48u, rd32(p + 8u));
    wr16(slot + 0x4cu, rd16(p + 0xcu));
    wr16(slot + 0x4eu, rd16(p + 0xeu));
    wr16(slot + 0x50u, rd16(p + 0x10u));
    wr16(slot + 0x52u, rd16(p + 0x12u));

    args.r[0] = slot;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    args.r[3] = (u32)i;
    (void)tc_call(0x8c08e0eau, &args);

    return (s32)slot;
}
