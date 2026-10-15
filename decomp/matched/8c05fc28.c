#include "tc_rt.h"

u32 fn_8c05fc28(u32 param_1, u32 param_2, s32 param_3)
{
    /* Frame base: original r15 - 0x38 after the prologue (the 0x20 local area).
     * The runtime does not expose r15, so the frame lives at this fixed guest address. */
    u32 frame = 0x8cfff000u;
    u32 base = (u32)param_3;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r10;
    u32 r12;
    u32 target;
    s32 r13;
    TcArgs args = {0};

    r2 = rd32(base + 0x34u);
    r10 = (u32)rd8(param_1);
    r12 = rd32(r2 + 0x38u);
    r10 = r10 << 2;

    wr32(frame + 0x10u, param_1);

    r2 = rd32(param_2);
    r1 = rd32(param_2 + 4u);
    wr32(frame + 0x14u, r2);
    wr32(frame + 0x18u, r1);
    r2 = rd32(param_2 + 8u);
    wr32(frame + 0x1cu, r2);

    r0 = rd32(base + 0x3cu);
    wr32(frame, r0);
    r2 = rd32(base + 0x24u);
    r1 = rd32(base + 0x28u);
    wr32(frame + 4u, r2);
    wr32(frame + 8u, r1);
    r2 = rd32(base + 0x2cu);
    wr32(frame + 0xcu, r2);

    if (r12 != 0u) {
        args.r[0] = rd32(frame);
        args.r[1] = param_2;
        args.r[2] = (u32)param_3;
        args.r[3] = 0u;
        r0 = tc_call(0x8c05b424u, &args);
        wr32(frame, r0);
    } else {
        r12 = 1u;
    }

    r13 = (s32)r12;
    while (r13 > 0) {
        r0 = rd32(frame);
        r0 = (u32)rd8(r0);
        r0 = r0 | r10;
        r0 = r0 << 2;
        target = rd32(0x8c0a7c70u + r0);

        args.r[0] = frame + 0x10u;
        args.r[1] = frame;
        args.r[2] = (u32)param_3;
        args.r[3] = 0u;
        r0 = tc_call(target, &args);
        if (r0 != 0u) {
            return 1u;
        }

        args.r[0] = rd32(frame);
        args.r[1] = frame;
        args.r[2] = (u32)param_3;
        args.r[3] = 0u;
        r0 = tc_call(0x8c05b424u, &args);
        wr32(frame, r0);
        r13 = r13 - 1;
    }

    return 0u;
}
