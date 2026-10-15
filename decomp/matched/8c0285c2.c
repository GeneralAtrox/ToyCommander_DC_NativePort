#include "tc_rt.h"

static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } cv;

    cv.u = bits;
    return cv.f;
}

void fn_8c0285c2(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    TcArgs args = {0};
    u32 frame;
    u32 slot;
    u32 k;

    /* Stack top 0x8cffe000 is r15 at entry; frame = r15 after the prologue (sts.l + add #-0x20). */
    frame = 0x8cffe000u - 0x24u;
    slot = frame - 4u;

    wr32(frame + 0x0u, param_6);
    wr32(frame + 0x4u, param_7);
    wrf32(frame + 0x10u, 0.0f);
    wr32(frame + 0x14u, param_1);
    wr32(frame + 0x18u, param_2);
    wr32(frame + 0x1cu, param_3);
    wr32(frame + 0x8u, param_4);
    wr32(frame + 0xcu, param_5);
    wr32(slot, 0xe0000000u);

    args.r[0] = frame + 0x10u;
    args.r[1] = frame + 0x8u;
    args.r[2] = rd32(slot + 0x4u);
    args.r[3] = rd32(slot + 0x8u);
    args.fr[0] = bits_to_f32(param_1);
    args.fr[1] = bits_to_f32(param_2);
    args.fr[2] = bits_to_f32(param_3);
    args.fr[3] = bits_to_f32(param_4);
    args.fr[4] = bits_to_f32(param_5);
    for (k = 0; k < 8u; k++) {
        args.s[k] = rd32(slot + 4u * k);
    }

    (void)tc_call(0x8c0583a6u, &args);
}
