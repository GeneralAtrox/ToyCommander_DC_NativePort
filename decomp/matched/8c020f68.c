#include "tc_rt.h"

void fn_8c020f68(s32 param_1, s32 param_2)
{
    u32 sp;
    u32 r4;
    u32 e;
    u32 pv;
    u32 cls;
    u32 q;
    u32 flags;

    sp = 0x8cffe000u - 4u;
    if (param_1 == 0) {
        return;
    }
    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bcu);
    } else {
        r4 = (u32)param_1;
    }
    e = rd32(rd32(0x8c0c78a0u) + 0x1c8u);
    e = rd32(e + ((r4 - 1u) << 2));
    pv = rd32(e + 0x100u);
    wr32(sp, pv);
    cls = rd32(pv);
    if (cls != 0xau && cls != 0xbu && cls != 0xcu) {
        return;
    }
    q = rd32(e + 0x10cu);
    flags = rd32(e + 0x64u);
    if ((flags & 0x80000u) != 0u && param_2 == 0) {
        wrf32(q + 0x15cu, 0.0f);
        wrf32(q + 0x160u, 0.0f);
        wr32(q + 0x50u, 0u);
        flags = rd32(e + 0x64u);
        wr32(e + 0x64u, flags & 0xfff7ffffu);
        return;
    }
    wr32(q + 0x50u, (u32)param_2);
    if (param_2 > 0) {
        flags = rd32(e + 0x64u);
        wr32(e + 0x64u, flags | 0x80000u);
    }
}
