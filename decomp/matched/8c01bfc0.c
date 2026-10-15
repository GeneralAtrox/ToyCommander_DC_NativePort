#include "tc_rt.h"

f32 fn_8c01bfc0(u32 param_r4)
{
    TcArgs args = { { param_r4, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    f32 fr0 = tc_callf(0x8c01c0e8u, &args);
    return -fr0;
}
