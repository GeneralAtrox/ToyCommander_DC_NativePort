#include "tc_rt.h"

u32 fn_8c042392(u32 param_1, u32 param_2)
{
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    fr6 = rdf32(param_2);
    fr5 = rdf32(param_1);
    fr8 = rdf32(param_2 + 4);
    fr7 = rdf32(param_1 + 4);
    fr9 = rdf32(param_1 + 8);
    fr4 = rdf32(param_2 + 8);

    if (fr5 == fr6) {
        if (fr7 == fr8) {
            if (fr9 == fr4) {
                return 1;
            }
        }
    }
    return 0;
}
