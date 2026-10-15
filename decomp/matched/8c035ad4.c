#include "tc_rt.h"

f32 fn_8c035ad4(f32 param_fr4)
{
    f32 fr3;

    fr3 = 1.0f;
    if (param_fr4 > fr3) {
        return 1.0f;
    }
    fr3 = -fr3;
    if (fr3 > param_fr4) {
        return -1.0f;
    }
    return param_fr4;
}
