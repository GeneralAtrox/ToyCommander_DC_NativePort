#include "tc_rt.h"

u32 fn_8c02018a(s32 param_r4)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes 7 words (0x1c bytes) and
       then does add #-0x14,r15, so the frame base is 0x30 below entry. */
    u32 frame = 0x8cffe000u - 0x30u;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r12;
    u32 r13;
    f32 fr0;
    f32 fr3;
    f32 fr4;
    TcArgs args1 = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };
    TcArgs args2 = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };

    r10 = 0u;
    if (param_r4 == 0) {
        return 0u;
    }

    r4 = (u32)param_r4;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    r6 = rd32(0x8c0c78a0u);
    r0 = rd32(r6 + 0x1c8u);
    r4 = rd32(r0 + r4);
    r3 = rd32(r4 + 0x100u);
    r1 = rd32(r3);
    if ((s32)r1 < 2) {
        return 0u;
    }

    r5 = rd32(r4 + 0x108u);
    r3 = rd32(r4 + 0x10cu);
    r8 = r5 + 0x24u;
    wr32(frame, r3);
    fr3 = rdf32(0x8c0202c8u);
    wrf32(frame + 4u, fr3);
    r13 = rd32(r6 + 0x228u);

    while (r13 != 0u) {
        r12 = rd32(r13 + 0x10cu);
        r3 = rd32(r13 + 0x64u);
        if ((r3 & 2u) == 0u) {
            r0 = rd32(r12 + 0x124u);
            if (r0 != 0xfffffffeu) {
                r2 = rd32(frame);
                r1 = rd32(r12 + 0x124u);
                r3 = rd32(r2 + 0x124u);
                if (r1 != r3) {
                    r9 = rd32(r13 + 0x108u);
                    r6 = r9 + 0x24u;

                    args1.r[0] = frame + 8u;
                    args1.r[1] = r8;
                    args1.r[2] = r6;
                    (void)tc_call(0x8c01ea0cu, &args1);

                    args2.r[0] = frame + 8u;
                    fr0 = tc_callf(0x8c0612e4u, &args2);
                    fr4 = fr0;
                    fr3 = rdf32(frame + 4u);
                    if (fr3 > fr4) {
                        wrf32(frame + 4u, fr4);
                        r10 = rd32(r13 + 0x84u);
                    }
                }
            }
        }
        r13 = rd32(r12 + 0x134u);
    }

    return r10;
}
