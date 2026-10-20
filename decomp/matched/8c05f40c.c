#include "tc_rt.h"

u32 fn_8c05f40c(u32 param_1, u32 param_2)
{
    /* r15 after the prologue (entry 0x8cffe000, 5 pushes, sub #0xe0) */
    u32 sp;
    u32 r11;
    u32 r13;
    u32 r0;
    u32 v;
    u32 v2;
    f32 f2;
    f32 f3;
    TcArgs t = {0};

    sp = 0x8cffdf0cu;

    wr32(sp + 0x00u, param_1);
    r13 = rd32(param_2) + 4u;
    r11 = rd32(param_1) + 4u;

    /* jsr 8c05d566: r4 = sp+0x10, r5 = r11, r6 = param_1+4 */
    t.r[0] = sp + 0x10u;
    t.r[1] = r11;
    t.r[2] = param_1 + 4u;
    (void)tc_call(0x8c05d566u, &t);

    /* jsr 8c05d566: r4 = sp+4, r5 = r13 (r10), r6 = param_2+4 */
    t.r[0] = sp + 0x04u;
    t.r[1] = r13;
    t.r[2] = param_2 + 4u;
    (void)tc_call(0x8c05d566u, &t);

    /* jsr 8c07eadc: r4 = sp+0x10, r5 = sp+4, fr4 = @(r11+0xc), fr5 = @(r10+0xc) */
    t.r[0] = sp + 0x10u;
    t.r[1] = sp + 0x04u;
    t.r[2] = 0u;
    t.r[3] = 0u;
    t.fr[0] = rdf32(r11 + 0x0cu);
    t.fr[1] = rdf32(r13 + 0x0cu);
    r0 = tc_call(0x8c07eadc, &t);
    if (r0 == 0u) {
        return 0u;
    }

    /* jsr 8c05d566: r4 = sp+4, r5 = r13+0x10, r6 = param_2+4 */
    t.r[0] = sp + 0x04u;
    t.r[1] = r13 + 0x10u;
    t.r[2] = param_2 + 4u;
    (void)tc_call(0x8c05d566u, &t);

    /* jsr 8c05d814: r4 = sp+0x64, r5 = r13+0x1c, r6 = r13+0x40, r7 = sp+4 */
    t.r[0] = sp + 0x64u;
    t.r[1] = r13 + 0x1cu;
    t.r[2] = r13 + 0x40u;
    t.r[3] = sp + 0x04u;
    (void)tc_call(0x8c05d814u, &t);

    /* copy block 1 into frame at sp+0x1c.. */
    v = rd32(r13 + 0x34u);
    v2 = rd32(r13 + 0x38u);
    wr32(sp + 0x1cu, v);
    wr32(sp + 0x20u, v2);
    v = rd32(r13 + 0x3cu);
    wr32(sp + 0x24u, v);

    /* jsr 8c05d532: r4 = sp+0x28, r5 = r13+0x1c */
    t.r[0] = sp + 0x28u;
    t.r[1] = r13 + 0x1cu;
    (void)tc_call(0x8c05d532u, &t);

    /* jsr 8c05d532: r4 = sp+0x34, r5 = r13+0x28 */
    t.r[0] = sp + 0x34u;
    t.r[1] = r13 + 0x28u;
    (void)tc_call(0x8c05d532u, &t);

    /* copy block 2 into frame at sp+0x40.. */
    v = rd32(r13 + 0x1cu);
    v2 = rd32(r13 + 0x20u);
    wr32(sp + 0x40u, v);
    wr32(sp + 0x44u, v2);
    v = rd32(r13 + 0x24u);
    wr32(sp + 0x48u, v);
    v = rd32(r13 + 0x28u);
    v2 = rd32(r13 + 0x2cu);
    wr32(sp + 0x4cu, v);
    wr32(sp + 0x50u, v2);
    v = rd32(r13 + 0x30u);
    wr32(sp + 0x54u, v);

    /* jsr 8c05d532: r4 = sp+0x58, r5 = r13+0x34 */
    t.r[0] = sp + 0x58u;
    t.r[1] = r13 + 0x34u;
    (void)tc_call(0x8c05d532u, &t);

    /* jsr 8c07eb14: r4 = sp+0xc4, r5 = sp+0x10, r6 = sp+0x64, r7 = sp+0x1c, fr4 = @(r11+0xc) */
    t.r[0] = sp + 0xc4u;
    t.r[1] = sp + 0x10u;
    t.r[2] = sp + 0x64u;
    t.r[3] = sp + 0x1cu;
    t.fr[0] = rdf32(r11 + 0x0cu);
    (void)tc_call(0x8c07eb14u, &t);

    f3 = rdf32(0x8c05f57cu);
    f2 = rdf32(sp + 0xdcu);
    if (f3 > f2) {
        r0 = 0u;
    } else {
        r0 = 1u;
    }
    return r0;
}
