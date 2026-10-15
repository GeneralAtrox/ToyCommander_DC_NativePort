#include "tc_rt.h"

void fn_8c021010(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 r5;
    u32 r0;
    u32 r6;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0 }, { 0 }, { 0 } };

    r4 = (u32)param_1;
    r5 = (u32)param_2;

    /* mov.l r13,@-r15: saved on every entry, restored on every exit */
    wr32(0x8cffdffcu, sh4_r(13));

    if (r4 == 0u) {
        return;
    }
    if (r5 == 0u) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }

    r0 = rd32(0x8c0c78a0u);
    r6 = (r4 - 1u) << 2;
    r0 = rd32(r0 + 456u);
    r6 = rd32(r0 + r6);
    r0 = rd32(r6 + 256u);
    r0 = rd32(r0);

    if (r0 == 10u) {
        r6 = 0u;
    } else if (r0 == 11u || r0 == 12u) {
        r6 = 2u;
    } else {
        return;
    }

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    (void)tc_call(0x8c049424u, &args);
    return;
}
