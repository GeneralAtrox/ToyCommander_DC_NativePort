#include "tc_rt.h"

void fn_8c08e672(s32 param_1, s32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args = {0};
    u32 frame;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r13;
    u32 r14;
    s32 q;

    r14 = (u32)param_2;
    r13 = param_4;
    /* the original's local slot at @r15 (r15 = 0x8cffe000 - 16 after the prologue) */
    frame = 0x8cffdff0u;

    wr32(frame, param_3);
    r2 = rd32((u32)param_1 + 4u);
    r1 = rd32(r2 + 8u);
    wr32(param_3, r1);

    if (r14 == 0u) {
        wr32(r13, 0u);
        return;
    }

    r1 = rd32(r14 + 4u);
    r3 = rd32(r1 + 0x40u);
    r2 = rd32(r3 + 0x88u);
    if (r2 == 0u) {
        args.r[0] = (u32)param_1;
        args.r[1] = r14;
        args.r[2] = param_3;
        args.r[3] = param_4;
        r0 = tc_call(0x8c08e608u, &args);

        r3 = rd32(frame);
        r3 = rd32(r3);
        r2 = r3;
        r3 = (r3 << 1) + r2;
        if ((s32)r3 < 0) {
            r3 = r3 + 3u;
        }
        q = (s32)r3 >> 2;
        q = q + 1;
        wr32(r13, r0 * (u32)q);
    } else {
        args.r[0] = (u32)param_1;
        args.r[1] = r14;
        args.r[2] = param_3;
        args.r[3] = param_4;
        r0 = tc_call(0x8c08e608u, &args);

        r2 = rd32(r14 + 4u);
        r3 = rd32(r2 + 0x40u);
        r1 = rd32(r3 + 0x88u);
        wr32(r13, r0 * r1);
    }
}
