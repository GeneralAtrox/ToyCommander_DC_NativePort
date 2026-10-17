#include "tc_rt.h"

s32 fn_8c08e59c(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 r1 = param_5;
    u32 r4 = (u32)param_1;
    u32 r2;
    u32 r3;

    if (r4 == 0) {
        wr32(param_2, 1);
        wr32(param_3, 22050);
        wr32(param_4, 22050);
        wr32(r1, 1);
        return 0;
    }

    r2 = rd32(r4 + 4);
    r3 = (u32)rd16(r2 + 0x2e);
    wr32(param_2, r3);

    r2 = rd32(r4 + 4);
    r3 = rd32(r2 + 0x30);
    wr32(param_3, r3);

    r2 = rd32(r4 + 4);
    r3 = (u32)rd16(r2 + 0x2c);
    wr32(r1, r3);

    if (r3 == 1) {
        r1 = rd32(r4 + 4);
        r3 = rd32(r1 + 0x34);
    } else {
        r2 = rd32(param_3);
        r3 = rd32(param_2);
        r3 = r2 * r3;
        r3 = r3 << 1;
    }

    wr32(param_4, r3);
    return (s32)(rd32(r4 + 4) + 0x2c);
}
