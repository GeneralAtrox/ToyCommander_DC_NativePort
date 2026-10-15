#include "tc_rt.h"

f32 fn_8c056224(s32 param_r4)
{
    TcArgs args = {0};
    s32 r0;
    f32 fr3;
    f32 fr2;
    f32 fr0;
    u32 p;

    if (param_r4 == 0) {
        return 0.0f;
    }

    args.r[0] = (u32)param_r4;
    r0 = (s32)tc_call(0x8c068320u, &args);

    fr3 = (f32)r0;
    if (r0 < 0) {
        fr3 = fr3 + 4294967296.0f;
    }

    p = rd32(0x8c0a783cu);
    fr2 = rdf32(p + 0x81cu);
    fr0 = fr3;
    fr0 = fr0 * fr2;
    return fr0;
}
