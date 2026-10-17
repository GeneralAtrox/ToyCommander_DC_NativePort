#include "tc_rt.h"

u32 fn_8c08e470(s32 param_1)
{
    u32 r0;
    u32 r1;
    s32 disp;
    u32 target;

    r0 = rd32((u32)param_1 + 0x14u);
    r0 = r0 + 0xffffffffu;
    if (r0 >= 0xeu) {
        return 0xffffffffu;
    }
    r0 = r0 << 1;
    r1 = r0;
    disp = (s32)(s16)rd16(0x8c08e488u + r1);
    target = 0x8c08e486u + (u32)disp;
    if (target == 0x8c08e4a4u) {
        return 1u;
    }
    if (target == 0x8c08e4a8u) {
        return 2u;
    }
    if (target == 0x8c08e4acu) {
        return 3u;
    }
    if (target == 0x8c08e4b0u) {
        return 4u;
    }
    return 0xffffffffu;
}
