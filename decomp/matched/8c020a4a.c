#include "tc_rt.h"

void fn_8c020a4a(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 index;
    u32 base;
    u32 obj;
    u32 dev;
    TcArgs args = {0};

    if (r4 == 0u) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    index = (r4 - 1u) << 2;
    base = rd32(rd32(0x8c0c78a0u) + 456u);
    obj = rd32(base + index);
    dev = rd32(obj + 268u);

    if (r5 == 0u) {
        u32 r2 = rd32(obj + 264u);

        wr32(dev + 0x74u, 0u);
        wr32(dev + 0x78u, 0u);
        args.r[0] = r2;
        args.r[1] = 1u;
        (void)tc_call(0x8c050c06u, &args);
        return;
    }

    args.r[0] = obj;
    args.r[1] = r5;
    (void)tc_call(0x8c0106acu, &args);
}
