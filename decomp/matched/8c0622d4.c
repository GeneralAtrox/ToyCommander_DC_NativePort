#include "tc_rt.h"

u32 fn_8c0622d4(u32 param_1, u32 param_2)
{
    /* The original loads all six values before its first compare (the bf/s delay slot loads the last one). */
    f32 a0 = rdf32(param_1);
    f32 b0 = rdf32(param_2);
    f32 a1 = rdf32(param_1 + 4);
    f32 b1 = rdf32(param_2 + 4);
    f32 a2 = rdf32(param_1 + 8);
    f32 b2 = rdf32(param_2 + 8);

    if (a0 != b0) {
        return 0;
    }
    if (a1 != b1) {
        return 0;
    }
    if (a2 != b2) {
        return 0;
    }
    return 1;
}
