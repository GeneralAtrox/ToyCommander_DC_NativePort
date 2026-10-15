#include "tc_rt.h"

/* Calls fn_8c01ca2c with r4 = p. Returns its r0. */
static u32 call_8c01ca2c(u32 p)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    args.r[0] = p;
    return tc_call(0x8c01ca2cu, &args);
}

/* Calls fn_8c01c0e8 with r4 = p. Returns its fr0. */
static f32 call_8c01c0e8(u32 p)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    args.r[0] = p;
    return tc_callf(0x8c01c0e8u, &args);
}

u32 fn_8c01dcc8(u32 param_1)
{
    /* r15 is 0x8cffe000 at entry; the frame is 0x24 bytes below it
     * (saved r13 and PR occupy the top 8 bytes of the entry frame). */
    u32 sp = 0x8cffe000u - 0x24u;
    u32 i;
    u32 r0_a;
    u32 r0_b;
    u32 r0_c;
    u32 r0_d;
    u32 r0_e;
    u32 r0_h;
    TcArgs args = {{0}, {0}, {0}, {0}};

    r0_a = call_8c01ca2c(param_1);
    wr32(sp + 0x0u, r0_a);
    r0_b = call_8c01ca2c(param_1);
    wr32(sp + 0x4u, r0_b);
    r0_c = call_8c01ca2c(param_1);
    wr32(sp + 0x8u, r0_c);
    r0_d = call_8c01ca2c(param_1);
    wr32(sp + 0xcu, r0_d);
    r0_e = call_8c01ca2c(param_1);
    wr32(sp + 0x18u, r0_e);
    wrf32(sp + 0x10u, call_8c01c0e8(param_1));
    wrf32(sp + 0x14u, call_8c01c0e8(param_1));
    r0_h = call_8c01ca2c(param_1);
    wr32(sp - 0x4u, r0_h);
    wr32(sp - 0x8u, r0_e);

    args.r[0] = r0_a;
    args.r[1] = r0_b;
    args.r[2] = r0_c;
    args.r[3] = r0_d;
    args.fr[0] = rdf32(sp + 0x10u);
    args.fr[1] = rdf32(sp + 0x14u);
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(sp - 0x8u + 4u * i);
    }
    (void)tc_call(0x8c022808u, &args);

    return 0;
}
