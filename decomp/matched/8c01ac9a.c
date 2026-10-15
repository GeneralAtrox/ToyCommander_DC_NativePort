#include "tc_rt.h"

void fn_8c01ac9a(u32 param_1, u32 param_2)
{
    /* entry r15 = 0x8cffe000; sts.l PR,@-r15 then add #-0x20,r15 gives the frame base.
     * The saved-PR slot (sp + 0x20) is not modelled: this code has no access to PR. */
    u32 sp = 0x8cffe000u - 0x24u;
    u32 i;
    f32 x;
    f32 y;
    f32 yy;
    f32 sum;
    f32 len;
    f32 l5;
    f32 l2;
    f32 l3;
    f32 k1;
    f32 k2;
    f32 k3;
    f32 r0f;
    f32 prod;
    f32 f4;
    f32 f1;
    f32 sin_v;
    f32 cos_v;
    f32 cos_m;
    f32 sin_m;
    s32 ti;
    TcArgs args = {0};

    wr32(sp + 0x14, param_1);
    wr32(sp + 0x10, param_2);
    x = rdf32(param_1);
    wrf32(sp + 0x1c, x);
    y = rdf32(param_2);
    wrf32(sp + 0x18, y);
    wr32(sp, sp + 0x18);

    yy = y * y;
    sum = x * x + yy;
    len = sh4_fsqrt_rm(sum);
    wrf32(sp + 4, len);
    if (!(1.0f > len)) {
        return;
    }

    args.r[0] = sp + 0x18;
    args.r[1] = param_2;
    args.fr[0] = y;
    args.fr[1] = x;
    wr32(sp, sp + 0x18);
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    r0f = tc_callf(0x8c067fe0u, &args);

    k1 = rdf32(0x8c01adb8u);
    prod = r0f * k1;
    ti = sh4_ftrc(prod);
    wr32(sp, (u32)ti);

    l5 = len;
    k2 = rdf32(0x8c01adbcu);
    l3 = l5 * l5;
    l2 = l5;
    l3 = l3 * l5;
    l2 = k2 * l3 + l2;
    k3 = rdf32(0x8c01adc0u);
    sh4_fsca((u32)ti, &sin_v, &cos_v);
    f4 = l2;
    f4 = f4 * k3;
    wrf32(sp + 8, sin_v);
    wrf32(sp + 0xc, cos_v);
    cos_m = rdf32(sp + 0xc);
    f1 = f4;
    f1 = f1 * cos_m;
    wrf32(param_1, f1);
    sin_m = rdf32(sp + 8);
    f4 = f4 * sin_m;
    wrf32(param_2, f4);
}
