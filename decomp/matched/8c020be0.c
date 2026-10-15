#include "tc_rt.h"

void fn_8c020be0(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5)
{
    u32 sp = 0x8cffdfb4u;
    u32 r4;
    u32 r0;
    u32 r3;
    u32 r13;
    TcArgs args1 = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    TcArgs args2 = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    wr32(sp + 0xc, param_r5);
    wrf32(sp + 0x0, param_fr4);
    wr32(sp + 0x4, param_r6);
    wrf32(sp + 0x8, param_fr5);

    if (param_r4 == 0) {
        return;
    }

    r4 = (u32)param_r4;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }

    r13 = (r4 - 1u) << 2;
    r0 = rd32(rd32(0x8c0c78a0u) + 456u);
    r13 = rd32(r0 + r13);
    r3 = rd32(r13 + 256u);
    r3 = rd32(r3);
    if ((s32)r3 < 5) {
        return;
    }

    r0 = rd32(r13 + 264u);
    wr32(sp + 0x10, r0);

    args1.r[0] = sp + 0x14u;
    args1.r[1] = r0;
    args1.r[2] = param_r5;
    (void)tc_call(0x8c0113b8u, &args1);

    args2.r[0] = r13;
    args2.r[1] = sp + 0x38u;
    args2.r[2] = rd32(sp + 0x4u);
    args2.fr[0] = rdf32(sp + 0x0u);
    args2.fr[1] = rdf32(sp + 0x8u);
    (void)tc_call(0x8c0475c0u, &args2);
}
