#include "tc_rt.h"

u32 fn_8c046ffa(u32 param_1, u32 param_2, u32 param_r5, u32 param_r6)
{
    /* Stack frame: r15 at entry is 0x8cffe000, the frame is 0x40 bytes below it.
       The original's sts.l PR,@-r15 saves the caller's PR at r15-4; PR is not
       visible from C, so that save and its matching lds.l are not modelled. */
    u32 frame = 0x8cffe000u - 0x40u;
    TcArgs args;
    u32 i;
    u32 p1;
    u32 p2;
    u32 v0;
    u32 v1;

    wr32(frame, param_1);
    wr32(frame + 4u, param_2);

    args.r[0] = frame + 8u;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    args.r[3] = param_2;
    for (i = 0; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(frame + 4u * i);
    }
    (void)tc_call(0x8c046f24u, &args);

    if (rd32(frame + 0x38u) != 0u) {
        v0 = rd32(frame + 0x2cu);
        p1 = rd32(frame);
        v1 = rd32(frame + 0x30u);
        wr32(p1, v0);
        wr32(p1 + 4u, v1);
        v0 = rd32(frame + 0x34u);
        wr32(p1 + 8u, v0);
        return 1u;
    }

    p2 = rd32(frame + 4u);
    p1 = rd32(frame);
    v0 = rd32(p2);
    v1 = rd32(p2 + 4u);
    wr32(p1, v0);
    wr32(p1 + 4u, v1);
    v0 = rd32(p2 + 8u);
    wr32(p1 + 8u, v0);
    return 0u;
}
