#include "tc_rt.h"

f32 fn_8c01ec8a(s32 param_r4, s32 param_r5)
{
    u32 r4 = (u32)param_r4;
    u32 r5 = (u32)param_r5;
    u32 r6 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 q1 = 0u;
    u32 q2 = 0u;
    u32 sp;
    u32 ok = 0u;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };
    f32 fr0;

    /* r15 after the prologue: 0x8cffe000 - 12 (saved r13, r12, PR) - 0x18 */
    sp = 0x8cffe000u - 0x24u;

    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    if (r4 != 0u && r5 != 0u && r4 != r5) {
        r6 = rd32(0x8c0c78a0u);
        r12 = rd32(rd32(r6 + 0x1c8u) + ((r4 - 1u) << 2));
        if ((rd32(r12 + 0x64u) & 2u) == 0u) {
            r13 = rd32(rd32(r6 + 0x1c8u) + ((r5 - 1u) << 2));
            if ((rd32(r13 + 0x64u) & 2u) == 0u &&
                (s32)rd32(rd32(r12 + 0x100u)) >= 2 &&
                (s32)rd32(rd32(r13 + 0x100u)) >= 2) {
                ok = 1u;
            }
        }
    }

    if (ok) {
        q1 = rd32(r12 + 0x108u);
        wr32(sp + 0xcu, rd32(q1 + 0x24u));
        wr32(sp + 0x10u, rd32(q1 + 0x28u));
        wr32(sp + 0x14u, rd32(q1 + 0x2cu));

        q2 = rd32(r13 + 0x108u);
        wr32(sp + 0x0u, rd32(q2 + 0x24u));
        wr32(sp + 0x4u, rd32(q2 + 0x28u));
        wr32(sp + 0x8u, rd32(q2 + 0x2cu));

        args.r[0] = sp + 0xcu;
        args.r[1] = sp;
        fr0 = tc_callf(0x8c061378u, &args);
        fr0 = sh4_fsqrt_rm(fr0);
    } else {
        fr0 = rdf32(0x8c01ed48u);
    }

    return fr0;
}
