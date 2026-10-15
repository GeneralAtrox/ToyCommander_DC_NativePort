#include "tc_rt.h"

u32 fn_8c054242(s32 param_1, s32 param_2)
{
    u32 base = (u32)param_1;
    u32 v;

    if (param_2 == 8) {
        v = rd32(base + 0x74);
        v = (v | 0x8u) & 0xFFFFFFFDu & 0xFFFFFFFBu;
        wr32(base + 0x74, v);
        return 1;
    }
    if (param_2 == 2) {
        v = rd32(base + 0x74);
        v = v & 0xFFFFFFF7u;
        wr32(base + 0x74, v);
        v = rd32(base + 0x74);
        v = v | 0x2u;
        wr32(base + 0x74, v);
        v = rd32(base + 0x74);
        v = v & 0xFFFFFFFBu;
        wr32(base + 0x74, v);
        return 1;
    }
    if (param_2 == 4) {
        v = rd32(base + 0x74);
        v = (v & 0xFFFFFFF7u) & 0xFFFFFFFDu;
        v = v | 0x4u;
        wr32(base + 0x74, v);
        return 1;
    }
    return 0;
}
