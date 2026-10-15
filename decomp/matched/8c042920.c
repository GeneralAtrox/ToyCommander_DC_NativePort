#include "tc_rt.h"

void fn_8c042920(s32 param_2)
{
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };
    u32 p = (u32)param_2;
    /* r15 after the prologue: entry r15 is 0x8cffe000, minus 8 pushed bytes and 0x58 frame bytes */
    u32 sp = 0x8cffe000u - 0x60u;
    u32 t;
    f32 fr;
    f32 c;

    wr32(sp + 0x54u, p);

    a.r[0] = p + 0xa8u; a.r[1] = p + 0xd8u; a.r[2] = p + 0x108u;
    fr = tc_callf(0x8c04273cu, &a);
    wrf32(p + 0x14u, fr);

    a.r[0] = p + 0x78u; a.r[1] = p + 0xa8u; a.r[2] = p + 0xd8u;
    fr = tc_callf(0x8c04273cu, &a);
    wrf32(p + 0x10u, fr);

    a.r[0] = p + 0x18u; a.r[1] = p + 0xa8u; a.r[2] = p + 0xd8u; a.r[3] = p + 0x108u;
    (void)tc_call(0x8c042524u, &a);

    a.r[0] = p + 0x78u; a.r[1] = p + 0xa8u;
    t = tc_call(0x8c042392u, &a);
    if (t == 0u) {
        a.r[0] = sp + 0x24u; a.r[1] = p + 0x78u; a.r[2] = p + 0xa8u; a.r[3] = p + 0xd8u;
        (void)tc_call(0x8c042524u, &a);
    } else {
        a.r[0] = sp; a.r[1] = p + 0x84u;
        (void)tc_call(0x8c062e1eu, &a);
        wr32(sp + 0x24u, rd32(sp + 0x18u));
        wr32(sp + 0x28u, rd32(sp + 0x1cu));
        wr32(sp + 0x2cu, rd32(sp + 0x20u));
    }

    a.r[0] = sp + 0x48u; a.r[1] = p + 0xd8u; a.r[2] = p + 0xa8u;
    (void)tc_call(0x8c042324u, &a);
    wr32(p + 0x24u, rd32(p + 0xa8u));
    wr32(p + 0x28u, rd32(p + 0xacu));
    wr32(p + 0x2cu, rd32(p + 0xb0u));
    wr32(p + 0x30u, rd32(sp + 0x24u));
    wr32(p + 0x34u, rd32(sp + 0x28u));
    wr32(p + 0x38u, rd32(sp + 0x2cu));

    /* fmov.s from the literal pool at 0x8c042b08 */
    c = rdf32(0x8c042b08u);
    a.r[0] = sp + 0x3cu; a.r[1] = sp + 0x48u; a.fr[0] = c;
    (void)tc_call(0x8c0422eau, &a);

    /* fldi1 fr4; fadd fr4,fr4 */
    a.fr[0] = 1.0f;
    a.fr[0] = a.fr[0] + a.fr[0];
    a.r[0] = sp + 0x30u; a.r[1] = sp + 0x24u;
    (void)tc_call(0x8c0422eau, &a);

    a.r[0] = p + 0x3cu; a.r[1] = sp + 0x3cu; a.r[2] = p + 0x18u;
    (void)tc_call(0x8c042324u, &a);

    a.r[0] = p + 0x3cu; a.r[1] = sp + 0x30u;
    (void)tc_call(0x8c042344u, &a);

    a.fr[0] = 1.0f;
    a.fr[0] = a.fr[0] + a.fr[0];
    a.r[0] = sp + 0x3cu; a.r[1] = sp + 0x48u;
    (void)tc_call(0x8c0422eau, &a);

    a.r[0] = p + 0x48u; a.r[1] = p + 0x18u; a.r[2] = sp + 0x24u;
    (void)tc_call(0x8c042304u, &a);

    a.r[0] = p + 0x48u; a.r[1] = sp + 0x3cu;
    (void)tc_call(0x8c042344u, &a);

    a.r[0] = p;
    (void)tc_call(0x8c04281eu, &a);
}
