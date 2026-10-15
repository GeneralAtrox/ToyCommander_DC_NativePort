#include "tc_rt.h"

void fn_8c0268a2(u32 param_r4, u32 param_r5)
{
    TcArgs args = {{param_r4, param_r5, 0u, 0u}, {0.0f}};
    (void)tc_call(0x8c0417f4u, &args);
}
