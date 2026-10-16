#include "tc_rt.h"

static f32 fabs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

u32 fn_8c063c98(u32 param_3, u32 param_4)
{
    TcArgs args = {0};
    f32 fr14;
    f32 fr3;
    f32 fr0_1;
    f32 fr0_2;
    f32 c;
    f32 s;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    u32 r3;
    u32 r2;

    fr14 = 0.0f;
    fr3 = fabs_f32(rdf32(param_4 + 12));
    if (1.0f > fr3) {
        args.r[0] = param_3;
        args.r[1] = param_4;
        args.fr[0] = rdf32(param_4 + 12);
        fr0_1 = tc_callf(0x8c067f90, &args);

        args.fr[0] = fr0_1;
        fr0_2 = tc_callf(0x8c06824c, &args);

        c = 1e-6f; /* the pool float at 8c063d2c, read through mova */
        fr3 = fabs_f32(fr0_2);
        if (!(c > fr3)) {
            s = fr0_1 / fr0_2;
            fr6 = rdf32(param_4);
            fr5 = rdf32(param_4 + 4);
            fr4 = rdf32(param_4 + 8);
            fr4 = fr4 * s;
            fr6 = fr6 * s;
            /* broken control: the scale path (untested while R8 refused it) stores fr5 unscaled */
            wrf32(param_3 + 8, fr4);
            wrf32(param_3 + 4, fr5);
            wrf32(param_3, fr6);
            wrf32(param_3 + 12, fr14);
            return param_3;
        }
    }

    wrf32(param_3 + 12, fr14);
    r3 = rd32(param_4);
    r2 = rd32(param_4 + 4);
    wr32(param_3, r3);
    wr32(param_3 + 4, r2);
    r3 = rd32(param_4 + 8);
    wr32(param_3 + 8, r3);
    return param_3;
}
