#include "tc_rt.h"

f32 fn_8c04f59a(s32 param_r4)
{
    f32 fr2;
    f32 fr3;

    /* _float FPUL,fr3 always runs (delay slot of bt/s) */
    fr3 = (f32)param_r4;
    /* negative input: add 2^32 (literal 0x4f800000) */
    if (param_r4 < 0) {
        fr2 = 4294967296.0f;
        fr3 = fr3 + fr2;
    }
    /* fmov fr3,fr0; fmov.s @r0,fr2; fmul fr2,fr0 */
    fr2 = rdf32(0x8c04f608u);
    return fr3 * fr2;
}
