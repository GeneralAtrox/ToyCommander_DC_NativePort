#include "tc_rt.h"

f32 fn_8c04f5b4(u32 param_r4)
{
    u32 r4 = param_r4;
    u32 r2;
    f32 fr0;
    f32 fr2;
    f32 fr3;

    /* tst r4,r4 / bf: a null pointer falls back to the global at 0x8c0fc0ec */
    if (r4 == 0) {
        r4 = 0x8c0fc0ecu;
    }

    r2 = rd32(r4 + 4);

    /* float FPUL,fr3 (signed int to float) */
    fr3 = (f32)(s32)r2;

    /* cmp/pz r2 / bt/s: negative values get 2^32 added (0x4f800000 literal) */
    if ((s32)r2 < 0) {
        fr2 = 4294967296.0f;
        fr3 = fr3 + fr2;
    }

    /* fmov fr3,fr0 / fmov.s @r0,fr2 / fmul fr2,fr0 */
    fr0 = fr3;
    fr2 = rdf32(0x8c04f608u);
    fr0 = fr0 * fr2;

    return fr0;
}
