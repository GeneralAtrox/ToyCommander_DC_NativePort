#include "tc_rt.h"

f32 fn_8c01276c(u32 param_r4, u32 param_r5, s32 param_r6, s32 param_r7, s32 param_6, s32 param_7, f32 param_fr4)
{
    s32 d;
    s32 e;
    f32 fr0;
    f32 fr2;
    f32 fr3;

    /* First axis: wrap (param_6 - r6) into [-32768, 32768] using the 65536 period. */
    d = (s32)((u32)param_6 - (u32)param_r6);
    if (d > 32768) {
        d = (s32)((u32)d - 65536u);
    } else if (d < -32768) {
        d = (s32)((u32)d + 65536u);
    }

    fr0 = param_fr4;
    fr3 = (f32)d;
    fr2 = (f32)param_r6;
    fr2 = fr2 + fr0 * fr3;
    wr32(param_r4, (u32)sh4_ftrc(fr2));

    /* Second axis: same wrap applied to (param_7 - r7). */
    e = (s32)((u32)param_7 - (u32)param_r7);
    if (e > 32768) {
        e = (s32)((u32)e - 65536u);
    } else if (e < -32768) {
        e = (s32)((u32)e + 65536u);
    }

    fr3 = (f32)e;
    fr2 = (f32)param_r7;
    fr2 = fr2 + fr0 * fr3;
    wr32(param_r5, (u32)sh4_ftrc(fr2));

    return fr0;
}
