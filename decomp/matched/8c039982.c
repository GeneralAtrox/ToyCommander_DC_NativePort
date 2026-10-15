#include "tc_rt.h"

u32 fn_8c039982(u32 param_1)
{
    f32 fr4 = 0.0f;
    u32 r4 = param_1;

    wrf32(r4, fr4);
    wrf32(r4 + 4u, fr4);
    r4 = r4 + 8u;
    return r4;
}
