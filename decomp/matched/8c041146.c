#include "tc_rt.h"

void fn_8c041146(s32 param_1)
{
    u32 r4 = (u32)param_1;
    TcArgs args = { { r4, 0x8c041014u, 0u, 0u } };

    wr32(r4 + 8u, r4 + 12u);
    (void)tc_call(0x8c04aefau, &args);
}
