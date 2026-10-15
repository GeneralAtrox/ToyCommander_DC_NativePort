#include "tc_rt.h"

static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return tc_call(target, &a);
}

static u32 call_rf(u32 target, u32 r4, u32 r5, f32 fr4)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = fr4;
    return tc_call(target, &a);
}

void fn_8c03923e(u32 param_1, u32 param_2, u32 param_r6)
{
    u32 sp = 0x8cffdfa4u;
    TcArgs a = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    f32 f;
    f32 f4;
    u32 r13;

    wr32(sp + 0x4, param_1);
    wr32(sp + 0x8, param_2);

    a.r[0] = param_2;
    a.r[1] = sp + 0xc;
    a.r[2] = param_r6;
    f = tc_callf(0x8c039028u, &a);

    wrf32(sp, f);
    wrf32(sp + 0x20, 0.0f);
    wrf32(sp + 0x1c, 0.0f);
    wrf32(sp + 0x18, 1.0f);
    f4 = rdf32(sp);
    call_rf(0x8c0385a8u, sp + 0x3c, sp + 0x18, f4);

    wrf32(sp + 0x18, 0.0f);
    wrf32(sp + 0x1c, 1.0f);
    f4 = rdf32(sp);
    call_rf(0x8c0385a8u, sp + 0x30, sp + 0x18, f4);

    wrf32(sp + 0x1c, 0.0f);
    wrf32(sp + 0x20, 1.0f);
    f4 = rdf32(sp);
    call_rf(0x8c0385a8u, sp + 0x24, sp + 0x18, f4);

    r13 = rd32(sp + 0x4);
    call_r(0x8c0385c2u, r13, sp + 0xc, sp + 0x3c);
    call_r(0x8c0385e2u, r13, sp + 0x30, 0);
    call_r(0x8c0385e2u, r13, sp + 0x24, 0);

    f4 = 1.0f;
    f4 = f4 + f4;
    call_rf(0x8c0385a8u, sp + 0x3c, sp + 0x3c, f4);
    f4 = 1.0f;
    f4 = f4 + f4;
    call_rf(0x8c0385a8u, sp + 0x30, sp + 0x30, f4);
    f4 = 1.0f;
    f4 = f4 + f4;
    call_rf(0x8c0385a8u, sp + 0x24, sp + 0x24, f4);

    wr32(sp + 0x8, r13 + 0xc);
    call_r(0x8c038600u, r13 + 0xc, r13, sp + 0x24);
    wr32(sp + 0x4, r13 + 0x18);
    call_r(0x8c038600u, r13 + 0x18, rd32(sp + 0x8), sp + 0x3c);
    call_r(0x8c0385c2u, r13 + 0x24, rd32(sp + 0x4), sp + 0x24);
    call_r(0x8c039058u, r13, sp + 0x30, 0);
}
