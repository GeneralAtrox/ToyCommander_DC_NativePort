#include "tc_rt.h"

u32 fn_8c0589cc(s32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 frame = 0x8cffe000u - 0x48u;
    u32 r9 = (u32)param_1;
    u32 r8 = 0;
    u32 r12 = 0;
    u32 r13;
    u32 r10;
    u32 r0;
    u32 g;

    wr32(frame + 4, param_2);
    wr32(frame, param_3);
    args.r[0] = rd32(frame + 4);
    args.r[1] = frame + 8;
    args.r[2] = param_3;
    r13 = tc_call(0x8c0735d0u, &args);
    if (r13 == 0) {
        goto ret0;
    }

    args.r[0] = r9;
    args.r[1] = frame + 8;
    args.r[2] = rd32(frame);
    r0 = tc_call(0x8c0585fc, &args);
    if (r0 == 0) {
        goto fail;
    }
    if (rd32(frame + 0x24) != 0) {
        r10 = rd32(frame + 0x28);
    } else {
        args.r[0] = r9;
        args.r[1] = r13;
        args.r[2] = rd32(frame + 0x10);
        r0 = tc_call(0x8c05881e, &args);
        r12 = r0;
        r10 = r0;
        if (r12 == 0) {
            goto fail;
        }
        args.r[0] = r13;
        tc_call(0x8c04f102, &args);
        r13 = 0;
    }

    do {
        r0 = tc_call(0x8c04bfe0, &args);
    } while (r0 != 0);

    args.r[0] = r10;
    args.r[1] = (rd32(frame + 0x8) * rd32(frame + 0xc)) << 1;
    tc_call(0x8c0611f0, &args);

    args.r[0] = r9 + 8;
    args.r[1] = r10;
    tc_call(0x8c06d144, &args);

    r10 = 0x8c0fcf04u;
    g = rd32(r10);
    if (g != 0) {
        args.r[0] = g;
        tc_call(0x8c04f102, &args);
    }
    if (rd32(0x8c0fce00u) == 0) {
        wr32(r10, r13);
    } else {
        wr32(r10, r8);
    }

    g = rd32(0x8c0fcf08u);
    if (g != 0) {
        args.r[0] = g;
        tc_call(0x8c04f102, &args);
    }
    wr32(0x8c0fcf08u, r12);
    return 1;

fail:
    if (rd32(0x8c0fce00u) == 0 && r13 != 0) {
        args.r[0] = r13;
        tc_call(0x8c04f102, &args);
    }
ret0:
    return 0;
}
