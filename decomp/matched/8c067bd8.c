#include "tc_rt.h"

s32 fn_8c067bd8(s32 param_1)
{
    u32 addr = (u32)param_1;
    s32 kind = (s16)rd16(addr + 0x44);
    s32 r5 = 0x80;
    s32 r3;

    if (kind == 1) {
        r5 = 0x2000;
    } else if (kind == 2) {
        r5 = 0x1240;
    } else if (kind == 3) {
        r5 = 0x880;
    }

    r3 = (s16)rd16(addr + 0x40);
    r3 = (s32)((u32)r3 << 8);
    r3 = (s32)((u32)r3 << 1);
    r5 = (s32)((u32)r5 + (u32)r3);

    return (s32)(addr + (u32)r5);
}
