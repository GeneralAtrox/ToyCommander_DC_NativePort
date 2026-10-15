#include "tc_rt.h"

f32 fn_8c01f3cc(s32 param_r4)
{
    /* r15 after the prologue: entry r15 (0x8cffe000) minus 3 pushes and add #-0xc. */
    const u32 frame = 0x8cffe000u - 24u;
    u32 r4 = (u32)param_r4;
    u32 p4;
    u32 p5;
    u32 r3;
    TcArgs args = {0};

    if (r4 == 0u) {
        return 0.0f;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    p4 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + ((r4 - 1u) << 2));
    p5 = rd32(p4 + 264u);
    if ((s32)rd32(rd32(p4 + 256u)) < 2) {
        return 0.0f;
    }
    if ((s32)rd32(rd32(p4 + 256u)) < 5) {
        return rdf32(p5 + 0x24u);
    }

    r3 = rd32(p5 + 0x34u);
    if (r3 != 0u) {
        if ((rd8(p5 + 0x30u) & 1u) != 0u) {
            args.r[0] = p5;
            (void)tc_callf(0x8c061498u, &args);
            args.r[0] = rd32(p5 + 0x34u) + 12u;
            (void)tc_callf(0x8c061c58u, &args);
            args.r[0] = frame;
            (void)tc_call(0x8c061488u, &args);
        } else {
            u32 v24 = rd32(p5 + 0x24u);
            u32 v28 = rd32(p5 + 0x28u);
            wr32(frame, v24);
            wr32(frame + 4u, v28);
            wr32(frame + 8u, rd32(p5 + 0x2cu));
        }
    }
    return rdf32(frame);
}
