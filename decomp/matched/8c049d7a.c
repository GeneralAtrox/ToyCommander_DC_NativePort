#include "tc_rt.h"

void fn_8c049d7a(s32 param_1)
{
    u32 r13;
    u32 r12;
    u32 r3;
    u32 r2;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    /* global 0x8c0d9044 gates the whole body */
    if (rd32(0x8c0d9044) == 0) {
        return;
    }

    r13 = (u32)param_1;
    r12 = rd32(0x8c0d9040);
    r3 = rd32(0x8c0d9048);
    r13 = r13 + r3;
    if (r12 != 0) {
        args.r[0] = r13;
        r13 = tc_call(r12, &args);
    }

    r2 = rd32(0x8c0d9050);
    wr32(0x8c0d905c, r13 | r2);
    r2 = rd32(0x8c0d9050);
    r2 = r2 + 0x100;
    wr32(0x8c0d9050, r2);
    wr32(0x8c0d905c + 4, 0);
}
