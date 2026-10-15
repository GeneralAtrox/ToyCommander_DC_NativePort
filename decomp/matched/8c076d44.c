#include "tc_rt.h"

void fn_8c076d44(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    s32 r5 = param_2;
    s32 r6;
    s32 r3;
    s32 r2;
    s32 r1;

    if (r4 == 0u) {
        return;
    }
    r6 = param_2;
    wr32(r4 + 0x14u, (u32)r5);
    wr32(r4 + 0x10u, (u32)r5);
    r5 = (s32)rd32(r4 + 0x18u);
    if (r6 >= r5) {
        r3 = (s32)((u32)rd32(r4 + 0x1cu) + (u32)r5);
        if (r6 < r3) {
            return;
        }
    }
    r3 = (s32)((u32)rd32(r4 + 0x10u) - 1u);
    wr32(r4 + 0x18u, (u32)r3);
    r2 = (s32)rd32(r4 + 0x18u);
    r3 = (s32)rd32(r4 + 0x1cu);
    r1 = (s32)rd32(r4 + 0x0cu);
    r2 = (s32)((u32)r2 + (u32)r3);
    if (r2 > r1) {
        r2 = (s32)(rd32(r4 + 0x0cu) - rd32(r4 + 0x1cu));
        wr32(r4 + 0x18u, (u32)r2);
    }
    r3 = (s32)rd32(r4 + 0x18u);
    if (r3 < 0) {
        wr32(r4 + 0x18u, 0u);
    }
}
