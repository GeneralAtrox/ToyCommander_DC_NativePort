#include "tc_rt.h"

/* Reinterprets the bits of a float argument as an integer register value. */
static u32 f32_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } c;
    c.f = x;
    return c.u;
}

u32 fn_8c04017c(s32 param_r4, f32 param_r5, f32 param_fr4)
{
    /* Guest r15 after the prologue. The prologue pushes r12, r13 and PR
       (caller values, not modelled here) below this address. */
    u32 sp = 0x8cffdfd0u;
    u32 r13 = (u32)param_r4;
    u32 r5 = f32_bits(param_r5);
    u32 p1;
    u32 p2;
    u32 p3;
    u32 r0v;
    u32 r2v;
    u32 r3v;
    u32 r4v;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4v;
    TcArgs a = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    wrf32(sp + 0, param_fr4);
    wr32(sp + 4, r5);

    p1 = rd32(r13 + 0x84);
    p2 = rd32(p1 + 0x108);
    p3 = rd32(r5 + 0x108);

    a.r[0] = sp + 0x18;
    a.r[1] = p2 + 0x24;
    a.r[2] = p3 + 0x24;
    (void)tc_call(0x8c03d0e0u, &a);

    fr3 = rdf32(sp + 0);
    fr2 = fr3;
    fr2 = fr2 * fr3;
    wrf32(sp + 0, fr2);

    a.r[0] = sp + 0x18;
    fr0 = tc_callf(0x8c0612e4u, &a);

    fr3 = rdf32(sp + 0);
    if (!(fr3 > fr0)) {
        return 0;
    }

    a.r[0] = sp + 0x18;
    a.r[1] = 0x8c0fd58cu;
    a.r[2] = p3 + 0x24;
    (void)tc_call(0x8c063198u, &a);

    a.r[0] = sp + 0x8;
    a.r[1] = sp + 0x18;
    r0v = tc_call(0x8c061f60u, &a);
    if (r0v == 0) {
        return 0;
    }

    fr4v = rdf32(sp + 0xc);
    r4v = rd32(r13 + 0x64);
    fr3 = (f32)(s32)r4v;
    if (fr3 > fr4v) {
        return 0;
    }

    r2v = rd32(r13 + 0x6c) + r4v;
    fr3 = (f32)(s32)r2v;
    if (fr4v > fr3) {
        return 0;
    }

    r2v = rd32(r13 + 0x68);
    fr2 = rdf32(sp + 0x10);
    fr3 = (f32)(s32)r2v;
    if (fr3 > fr2) {
        return 0;
    }

    r3v = rd32(r13 + 0x70);
    r2v = rd32(r13 + 0x68);
    fr2 = rdf32(sp + 0x10);
    r2v = r2v + r3v;
    fr3 = (f32)(s32)r2v;
    if (fr2 > fr3) {
        return 0;
    }

    a.r[0] = rd32(r13 + 0x84);
    a.r[1] = r13 + 0x130;
    a.r[2] = p3 + 0x24;
    r0v = tc_call(0x8c047042u, &a);
    if (r0v == r5 || r0v == 0) {
        return 1;
    }
    return 0;
}
