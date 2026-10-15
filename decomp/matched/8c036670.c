#include "tc_rt.h"

void fn_8c036670(u32 param_1)
{
    u32 flags;
    s32 global_val;
    s32 word0;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    flags = rd32(param_1 + 0x64);
    if ((flags & 0x4000u) == 0) {
        return;
    }

    global_val = (s32)rd32(0x8c0a76c4u);
    fr3 = (f32)global_val;
    if (global_val < 0) {
        fr3 = fr3 + 4294967296.0f;
    }

    word0 = (s32)rd32(param_1);
    fr2 = (f32)word0;
    if (word0 < 0) {
        fr2 = fr2 + 4294967296.0f;
    }

    fr1 = rdf32(0x8c036780u);
    fr2 = fr2 + fr1;

    if (fr3 > fr2) {
        flags = rd32(param_1 + 0x64);
        flags = flags & 0xffffbfffu;
        wr32(param_1 + 0x64, flags);
        wr32(param_1, 0u);
    }
}
