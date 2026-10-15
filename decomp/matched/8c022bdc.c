#include "tc_rt.h"

void fn_8c022bdc(u32 param_1, u32 param_2, s32 param_3, s32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    u32 count;
    u32 idx;
    u32 mode;
    u32 dst;
    f32 fr3;

    count = rd32(0x8c0a5aac);
    if ((s32)count >= 0x20) {
        return;
    }
    if (rd32(0x8c0a5a7c) == 0) {
        return;
    }
    mode = rd32(0x8c0a5aa8);
    if (mode == 0) {
        return;
    }
    if (mode == 3) {
        idx = rd32(0x8c0a5aa4);
        wr32(0x8c0c8670 + idx * 0x2c, count);
    } else if (mode == 1) {
        idx = rd32(0x8c0a5aa4);
        wr32(0x8c0c8000 + idx * 0x3c, count);
    } else if (mode == 2) {
        idx = rd32(0x8c0a5aa4);
        wr32(0x8c0c83d4 + idx * 0x58, count);
    }

    dst = 0x8c0c892c + rd32(0x8c0a5aac) * 0x38;
    fr3 = (f32)param_3;
    wr32(dst + 0x1c, param_5);
    wr32(dst + 0x30, param_5);
    wrf32(dst + 0x0c, fr3);
    wrf32(dst + 0x24, fr3);
    fr3 = (f32)param_4;
    wrf32(dst + 0x10, fr3);
    wrf32(dst + 0x28, fr3);
    wr32(dst + 0x14, param_1);
    wr32(dst + 0x2c, param_1);
    wr32(dst + 0x18, param_2);
    wr32(dst + 0x34, param_2);
    wr32(dst + 0x00, rd32(0x8c0a76c4));
    wr32(dst + 0x04, param_6);
    wr32(dst + 0x20, param_7);
    wr32(dst + 0x08, 1u);
    wr32(0x8c0a5aa8, 0u);
    wr32(0x8c0a5aac, rd32(0x8c0a5aac) + 1u);
}
