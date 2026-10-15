#include "tc_rt.h"

u32 fn_8c027ddc(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 idx;
    s32 r6;
    u32 r13;
    u32 entry;
    u32 flag;
    u32 i;
    u32 ret;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    wr32(0x8c0a5e54u, r5);
    wr32(0x8c0a5e58u, r4);

    wr32(0x8c0a5e64u, 0);
    if ((r4 == 8 && r5 == 1) || r5 == 7) {
        wr32(0x8c0a5e64u, 1);
    }

    idx = (r4 - 1) * 8 + r5;
    r6 = (s32)(idx - 1);
    wr32(0x8c0a5e5cu, r4 * 8 + r5 - 1);
    if (r6 < 0 || r6 > 87) {
        return 0;
    }

    r13 = ((u32)r6 + 1) * 4;
    entry = rd32(0x8c0d3ddcu + r13);
    if (entry == 0) {
        return 0;
    }

    if (r6 >= 64 && r6 <= 71) {
        flag = 1;
    } else {
        flag = 0;
    }
    wr32(0x8c0a5ac4u, flag);

    for (i = 0; i < 8; i++) {
        wr8(0x8c0a5c08u + i, rd8(0x8c09f940u + i));
    }

    args.r[0] = entry;
    ret = tc_call(0x8c04ca3cu, &args);

    args.r[0] = 0x8c0a5c08u;
    args.r[1] = ret;
    tc_call(0x8c0682e4u, &args);

    return 1;
}
