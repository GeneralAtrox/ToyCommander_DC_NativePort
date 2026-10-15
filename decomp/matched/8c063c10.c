#include "tc_rt.h"

u32 fn_8c063c10(u32 param_r4, u32 param_r5)
{
    TcArgs args1 = {0};
    TcArgs args2 = {0};
    f32 a;
    f32 b;
    f32 s;
    f32 two;
    f32 inv;
    f32 x4;
    f32 x5;
    f32 x6;
    f32 t7;
    f32 lit;
    s32 q;

    /* prologue: mov.l r13,@-r15; mov.l r12,@-r15; fmov.s fr15,@-r15; fmov.s fr14,@-r15; sts.l PR,@-r15 */
    wr32(0x8cffdffc, param_r5);
    wr32(0x8cffdff8, param_r4);
    wrf32(0x8cffdff4, sh4_fr(15));
    wrf32(0x8cffdff0, sh4_fr(14));
    wr32(0x8cffdfec, 0);

    /* jsr 0x8c0612e4 with r4 = r5 */
    args1.r[0] = param_r5;
    a = tc_callf(0x8c0612e4, &args1);

    /* fcmp/gt fr3(0.0), fr15: a > 0 */
    if (a > 0.0f) {
        /* mov #0xc,r0; fmov.s @(r0,r13),fr4 */
        args2.fr[0] = rdf32(param_r5 + 12);
        /* jsr 0x8c067f90 */
        b = tc_callf(0x8c067f90, &args2);

        s = sh4_fsqrt_rm(a);
        two = 2.0f;
        t7 = b * two;

        x5 = rdf32(param_r5);
        x6 = rdf32(param_r5 + 4);
        x4 = rdf32(param_r5 + 8);

        inv = 1.0f / s;
        x4 = x4 * inv;
        x5 = x5 * inv;
        x6 = x6 * inv;

        wrf32(param_r4 + 12, x4);
        wrf32(param_r4 + 8, x6);
        wrf32(param_r4 + 4, x5);

        /* literal at 0x8c063d28 via mova + fmov.s @r0,fr3 */
        lit = rdf32(0x8c063d28);
        t7 = t7 * lit;
        q = sh4_ftrc(t7);
        wr32(param_r4, (u32)q);
    } else {
        wrf32(param_r4 + 12, 1.0f);
        wrf32(param_r4 + 8, 0.0f);
        wrf32(param_r4 + 4, 0.0f);
        wr32(param_r4, 0);
    }

    return param_r4;
}
