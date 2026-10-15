#include "tc_rt.h"

void fn_8c06f172(u32 param_1, s32 param_2, u32 param_r6)
{
    u32 r13 = param_1;
    u32 r3 = r13 + 0x60;
    u32 r2 = r13 + 0x350;
    u32 r3b = r13 + 0x640;
    TcArgs a = {{0}, {0}, {0}, {0}};

    wrf32(r13 + 0x934, 1.0f);
    wrf32(r13 + 0x34, 0.0f);
    wr32(r13 + 0x4c, 0);
    wr32(r13, 0);
    wr32(r13 + 0x40, r3);
    wr32(r13 + 0x44, r2);
    wr32(r13 + 0x48, r3b);

    if (param_2 != 0) {
        a.r[0] = r13;
        a.r[1] = (u32)param_2;
        a.r[2] = param_r6;
        (void)tc_call(0x8c06f26a, &a);
        return;
    }

    wr32(r13 + 0x38, 30);
    wr32(r13 + 0x3c, 30);
    wr32(rd32(r13 + 0x44), 0);
    wr32(rd32(r13 + 0x44) + 4, 0);

    a.r[0] = 30;
    a.r[1] = rd32(r13 + 0x40) + 8;
    (void)tc_call(0x8c050fe8, &a);

    a.r[0] = 30;
    a.r[1] = rd32(r13 + 0x44) + 8;
    (void)tc_call(0x8c050fe8, &a);

    a.r[0] = 30;
    a.r[1] = rd32(r13 + 0x48) + 8;
    (void)tc_call(0x8c050fe8, &a);
}
