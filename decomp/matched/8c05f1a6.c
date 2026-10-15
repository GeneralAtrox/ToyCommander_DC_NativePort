#include "tc_rt.h"

/* Integer argument registers r4..r7 for a call. */
static TcArgs int_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs t = {0};
    t.r[0] = r4;
    t.r[1] = r5;
    t.r[2] = r6;
    t.r[3] = r7;
    return t;
}

u32 fn_8c05f1a6(u32 param_1, u32 param_2)
{
    /* Entry r15 is 0x8cffe000. The prologue pushes 7 words (28 bytes) and then
       adds -0xe0, so the frame base is 0x8cffe000 - 28 - 224. */
    u32 f = 0x8cffdf04u;
    TcArgs t;
    u32 a = rd32(param_1);     /* r13 = *param_1 */
    u32 b = rd32(param_2);     /* r11 = *param_2 */
    u32 a4 = a + 4u;
    u32 b4 = b + 4u;
    u32 r0;

    t = int_args(f + 0x58u, a4, param_1 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &t);

    t = int_args(f + 0x4cu, b4, param_2 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &t);

    t = int_args(f + 0x58u, f + 0x4cu, 0u, 0u);
    t.fr[0] = rdf32(a + 0x10u);
    t.fr[1] = rdf32(b + 0x10u);
    r0 = tc_call(0x8c07eadc, &t);
    if (r0 == 0u) {
        return 0u;
    }

    t = int_args(f + 0x58u, a + 0x14u, param_1 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &t);

    t = int_args(f + 0x64u, a + 0x20u, a + 0x44u, f + 0x58u);
    (void)tc_call(0x8c05d814u, &t);

    t = int_args(f + 0x58u, b + 0x14u, param_2 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &t);

    t = int_args(f + 0x4cu, b + 0x20u, param_2 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &t);

    wr32(f + 4u, rd32(a + 0x38u));
    wr32(f + 8u, rd32(a + 0x3cu));
    wr32(f + 0xcu, rd32(a + 0x40u));
    t = int_args(f + 0x10u, a + 0x20u, 0u, 0u);
    (void)tc_call(0x8c05d532u, &t);

    t = int_args(f + 0x1cu, a + 0x2cu, 0u, 0u);
    (void)tc_call(0x8c05d532u, &t);

    wr32(f + 0x28u, rd32(a + 0x20u));
    wr32(f + 0x2cu, rd32(a + 0x24u));
    wr32(f + 0x30u, rd32(a + 0x28u));
    wr32(f + 0x34u, rd32(a + 0x2cu));
    wr32(f + 0x38u, rd32(a + 0x30u));
    wr32(f + 0x3cu, rd32(a + 0x34u));
    t = int_args(f + 0x40u, a + 0x38u, 0u, 0u);
    (void)tc_call(0x8c05d532u, &t);

    /* Stack argument s0 at f-4 and s1 at f (the pushed word at @(4,r15)). */
    wr32(f - 4u, f + 0x4cu);
    wr32(f, b + 0x2cu);
    t = int_args(f + 0xc4u, f + 0x64u, f + 4u, f + 0x58u);
    t.fr[0] = rdf32(b + 0x2cu);
    t.fr[1] = rdf32(b + 0x30u);
    t.s[0] = f + 0x4cu;
    t.s[1] = b + 0x2cu;
    return tc_call(0x8c080098u, &t);
}
