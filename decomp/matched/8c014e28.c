#include "tc_rt.h"

f32 fn_8c014e28(s32 param_r4)
{
    if (param_r4 == 0) {
        return 0.0f;
    }
    return rdf32((u32)param_r4 + 0x2cu);
}
