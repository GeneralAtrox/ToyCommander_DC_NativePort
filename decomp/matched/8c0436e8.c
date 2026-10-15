#include "tc_rt.h"

/* Calls a function that takes integer arguments in r4 and r5. */
static void call_int(u32 target, u32 r4, u32 r5)
{
    TcArgs args = { { r4, r5, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    (void)tc_call(target, &args);
}

/* Calls a function that takes one float argument in fr4 and returns fr0. */
static f32 call_flt(u32 target, f32 fr4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    args.fr[0] = fr4;
    return tc_callf(target, &args);
}

void fn_8c0436e8(u32 param_2, u32 param_3)
{
    u32 g;
    u32 b;
    u32 a;
    f32 x0;
    f32 x1;
    f32 x2;
    f32 r1;
    f32 r2;
    f32 r3;
    s32 t;

    g = rd32(0x8c0c78a0);
    b = rd32(g + 0xcc);

    call_int(0x8c063588, param_3, param_3);
    call_int(0x8c063606, b + 0xc, param_3);
    call_int(0x8c06363c, b + 0x30, param_3);
    call_int(0x8c06366c, b + 0x30, param_3);
    call_int(0x8c0635b8, param_3, param_3);
    call_int(0x8c063588, param_3 + 0xc, param_3);
    call_int(0x8c063606, b + 0xc, param_3);
    call_int(0x8c06363c, b + 0x30, param_3);
    call_int(0x8c0635b8, param_3 + 0xc, param_3);

    a = param_3 + 0xc;
    x0 = rdf32(a);
    x1 = rdf32(a + 4);
    x2 = rdf32(a + 8);
    r1 = call_flt(0x8c06803c, x0);
    r2 = call_flt(0x8c06803c, x1);
    r3 = call_flt(0x8c06803c, x2);
    wrf32(a + 8, r3);
    wrf32(a + 4, r2);
    wrf32(a, r1);

    t = sh4_ftrc(rdf32(param_3));
    wr32(param_2, (u32)t);
    t = sh4_ftrc(rdf32(param_3 + 4));
    wr32(param_2 + 4, (u32)t);
    t = sh4_ftrc(rdf32(param_3 + 8));
    wr32(param_2 + 8, (u32)t);
    t = sh4_ftrc(rdf32(param_3 + 0xc));
    wr32(param_2 + 0xc, (u32)t);
    t = sh4_ftrc(rdf32(param_3 + 0x10));
    wr32(param_2 + 0x10, (u32)t);
    t = sh4_ftrc(rdf32(param_3 + 0x14));
    wr32(param_2 + 0x14, (u32)t);
}
