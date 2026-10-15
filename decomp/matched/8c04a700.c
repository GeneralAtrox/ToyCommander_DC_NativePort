#include "tc_rt.h"

void fn_8c04a700(s32 param_1, u32 param_2)
{
    u32 p = (u32)param_1;
    u32 entry;
    u32 c;
    u32 c1;

    entry = 0x8c0d99a8u + p * 36u;
    c = rd32(0x8c0a731cu);
    wr32(entry, c);
    c1 = rd32(0x8c0a731cu) + 1u;
    wr32(0x8c0a731cu, c1);
    if (c1 == 0u) {
        wr32(0x8c0a731cu, 1u);
    }
    wr8(0x8c0d9068u + p, (u8)0xff);
    wr32(entry + 0x4u, rd32(param_2 + 0x14u));
    wr32(entry + 0x8u, rd32(param_2 + 0xcu));
    wr32(entry + 0xcu, rd32(param_2));
    wr32(entry + 0x10u, rd32(param_2 + 0x4u));
    wr32(entry + 0x14u, rd32(param_2 + 0x4u));
    wrf32(entry + 0x18u, 0.0f);
    wr8(entry + 0x22u, (u8)1);
    wr16(entry + 0x1cu, (u16)0);
    wr8(entry + 0x23u, (u8)0);
}
