#include "tc_rt.h"

s32 fn_8c0770b8(s32 param_1, s32 param_2, s32 param_3)
{
    u32 r0;
    u32 r7;
    u32 r2;
    u32 r1;

    r0 = rd32((u32)param_1 + 4u);
    r7 = rd32((u32)param_1 + 0x20u);
    if ((s32)r0 <= 0) {
        return 0;
    }
    for (;;) {
        r2 = rd32(r7 + 0x1cu);
        if (r2 == (u32)param_2) {
            r1 = rd32(r7 + 0x10u);
            if (r1 == (u32)param_3) {
                return (s32)r7;
            }
        }
        r0 = r0 - 1u;
        r7 = r7 + 0x54u;
        if ((s32)r0 <= 0) {
            return 0;
        }
    }
}
