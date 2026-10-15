#include "tc_rt.h"

void fn_8c01f55a(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 r6;
    u32 r7;

    if (param_1 == 0) {
        return;
    }
    r4 = (u32)param_1;
    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bc);
    }
    r4 = rd32(rd32(rd32(0x8c0c78a0) + 0x1c8) + ((r4 - 1u) << 2));
    if (rd32(rd32(r4 + 0x100)) != 3u) {
        return;
    }
    r7 = 0x80000000u;
    r6 = rd32(r4 + 0x108);
    if (param_2 == 0) {
        if ((rd32(r6 + 0x30) & r7) == 0) {
            return;
        }
        wr32(r6 + 0x30, rd32(r6 + 0x30) & 0x7fffffffu);
        wr32(r4 + 0x64, rd32(r4 + 0x64) | 0x400u);
        return;
    }
    if ((rd32(r6 + 0x30) & r7) != 0) {
        return;
    }
    wr32(r6 + 0x30, rd32(r6 + 0x30) | r7);
    wr32(r4 + 0x64, rd32(r4 + 0x64) | 0x400u);
}
