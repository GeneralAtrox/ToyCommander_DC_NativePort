#include "tc_rt.h"

f32 fn_8c067f90(f32 param_fr4)
{
    TcArgs args = {0};
    union {
        f32 f;
        u32 u;
    } v;
    f32 result;
    u32 bits;

    args.fr[0] = param_fr4;
    result = tc_callf(0x8c082720, &args);
    v.f = result;
    bits = v.u;

    if ((bits & 0x7f800000) == 0x7f800000) {
        if ((bits & 0x007fffff) == 0) {
            wr32(0x8c1129f4, 1100);
        } else {
            wr32(0x8c1129f4, 1101);
        }
    }
    return result;
}
