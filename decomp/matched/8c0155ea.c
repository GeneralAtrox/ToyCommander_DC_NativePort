#include "tc_rt.h"

u32 fn_8c0155ea(u32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    f32 call1;
    f32 call2;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    /* The original keeps its inputs and call results in the frame (r15+0..0x14).
     * They are kept in locals here, so the frame needs no guest memory. */
    if (param_r5 == 0) {
        return 0;
    }

    args.r[0] = (u32)param_r5;
    call1 = tc_callf(0x8c014e18, &args);
    args.r[0] = (u32)param_r5;
    call2 = tc_callf(0x8c014e28, &args);

    fr8 = param_fr6;
    fr7 = param_fr5 + call2;
    fr6 = param_fr4 + call1;

    args.r[0] = param_r4;
    args.r[1] = (u32)param_r5;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    (void)tc_call(0x8c014ece, &args);
    return 1;
}
