#include "tc_rt.h"

void fn_8c097c58(s32 param_1)
{
    u32 p;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 base;

    p = (u32)param_1;

    r3 = rd32(p + 0x44);
    r2 = rd32(p + 0x4c);
    if ((s32)r2 >= (s32)r3) {
        goto LAB_9a;
    }

    r5 = rd32(p + 0x4c);
    base = rd32(p + 0x38);
    r5 = base + (r5 * 12u);
    if ((rd8(r5 + 9u) & 3u) != 3u) {
        goto LAB_9a;
    }

LAB_7e:
    r2 = rd32(p + 0x4c) + 1u;
    wr32(p + 0x4c, r2);
    r3 = rd32(p + 0x44);
    if ((s32)r2 >= (s32)r3) {
        goto LAB_9a;
    }

    r5 = r5 + 12u;
    if ((rd8(r5 + 9u) & 3u) == 3u) {
        goto LAB_7e;
    }

LAB_9a:
    r1 = rd32(p + 0x38);
    r2 = rd32(p + 0x4c);
    r2 = r1 + (r2 * 12u);
    r3 = rd32(r2);
    r2 = rd32(p + 0x24);
    r2 = r2 + r3;
    r2 = r2 - 1u;
    wr32(p + 0x64, r2);
}
