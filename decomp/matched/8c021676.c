#include "tc_rt.h"

void fn_8c021676(s32 param_r4, f32 param_fr4)
{
    u32 r3;
    u32 r4;
    f32 fr4;
    f32 fr5;

    if (param_r4 == 0) {
        return;
    }
    r4 = (u32)param_r4;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = (r4 - 1u) << 2;
    r4 = rd32(rd32(rd32(0x8c0c78a0u) + 0x1c8u) + r4);
    r3 = rd32(r4 + 0x100u);
    r3 = rd32(r3);
    if ((s32)r3 <= 9) {
        return;
    }
    fr4 = param_fr4;
    fr5 = 1.0f;
    r4 = rd32(r4 + 0x10cu);
    if (fr4 > fr5) {
        fr4 = fr5;
    } else {
        fr5 = -fr5;
        if (fr5 > fr4) {
            fr4 = fr5;
        }
    }
    wrf32(r4 + 0x15cu, fr4);
}
