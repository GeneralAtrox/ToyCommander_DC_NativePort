#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 frame)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(frame + 4u * i);
    }
}

void fn_8c05bee8(s32 param_1, u32 param_r4)
{
    /* r15 at entry is 0x8cffe000; the four pushes and add #-0x10 leave it at 0x8cffdfe0 */
    u32 frame = 0x8cffdfe0u;
    TcArgs args = {0};
    f32 sin_v;
    f32 cos_v;
    u32 r11;
    u32 r12;

    wr32(frame, (u32)param_1);
    wrf32(frame + 12u, 0.0f);

    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    fill_stack_args(&args, frame);
    (void)tc_callf(0x8c0613ccu, &args);

    r12 = 0;
    r11 = 0;
    while (r12 < 16u) {
        sh4_fsca(r11, &sin_v, &cos_v);
        wrf32(frame + 8u, sin_v);
        wrf32(frame + 4u, cos_v);

        args.r[0] = rd32(frame) + 12u * r12;
        args.r[1] = frame + 4u;
        args.r[2] = r11;
        fill_stack_args(&args, frame);
        (void)tc_call(0x8c061bc8u, &args);

        r12 = r12 + 1u;
        r11 = r11 + 4096u;
    }
}
