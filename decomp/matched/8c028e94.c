#include "tc_rt.h"

void fn_8c028e94(u32 param_2)
{
    /* sp models r15 after the prologue (fixed frame base of the test harness). */
    u32 sp = 0x8cffdfa0u;
    u32 g = 0x8c0d2228u;
    u32 q;
    f32 fr4;
    f32 fr5;
    TcArgs a;

    wr32(sp, param_2);

    a.r[0] = 0u;
    a.r[1] = 0u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    tc_call(0x8c053f54u, &a);

    a.r[0] = sp + 0x28u;
    a.r[1] = rd32(sp);
    a.r[2] = 0u;
    a.r[3] = 0u;
    tc_call(0x8c0624b6u, &a);

    fr4 = 0.0f;
    wrf32(sp + 0x4cu, fr4);
    wrf32(sp + 0x54u, fr4);
    wrf32(sp + 0x50u, fr4);

    fr4 = 1.0f;
    fr5 = fr4;
    wrf32(sp + 0x1cu, fr5);
    wrf32(sp + 0x24u, fr5);
    wrf32(sp + 0x20u, fr5);
    wrf32(sp + 0x8u, fr4);
    wrf32(sp + 0x4u, fr4);
    wrf32(sp + 0xcu, fr4);
    wrf32(sp + 0x10u, fr4);
    wr32(sp + 0x18u, sp + 0x1cu);
    wr32(sp + 0x14u, 0x80000001u);
    wr32(sp, sp + 0x28u);

    a.r[0] = g;
    a.r[1] = 256u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    tc_call(0x8c04eed8u, &a);

    q = rd32(sp);
    wr32(g + 0x00u, rd32(q + 0x00u));
    wr32(g + 0x04u, rd32(q + 0x04u));
    wr32(g + 0x08u, rd32(q + 0x08u));
    wr32(g + 0x0cu, rd32(q + 0x0cu));
    wr32(g + 0x10u, rd32(q + 0x10u));
    wr32(g + 0x14u, rd32(q + 0x14u));
    wr32(g + 0x18u, rd32(q + 0x18u));
    wr32(g + 0x1cu, rd32(q + 0x1cu));
    wr32(g + 0x20u, rd32(q + 0x20u));
    wr32(g + 0x24u, rd32(q + 0x24u));
    wr32(g + 0x28u, rd32(q + 0x28u));
    wr32(g + 0x2cu, rd32(q + 0x2cu));
    wr32(g + 0x30u, rd32(sp + 0x14u));
    q = rd32(sp + 0x18u);
    wr32(g + 0x34u, rd32(q + 0x00u));
    wr32(g + 0x38u, rd32(q + 0x04u));
    wr32(g + 0x3cu, rd32(q + 0x08u));

    fr5 = rdf32(sp + 0x8u);
    fr4 = rdf32(sp + 0x4u);
    a.r[0] = g;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    tc_call(0x8c053e9cu, &a);

    fr5 = rdf32(sp + 0xcu);
    fr4 = rdf32(sp + 0x10u);
    a.r[0] = g;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    tc_call(0x8c053f06u, &a);

    a.r[0] = g;
    tc_call(0x8c053f18u, &a);
}
