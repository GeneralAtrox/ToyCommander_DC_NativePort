#include "tc_rt.h"

void fn_8c054d54(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 base = 0x8c0a781cu;

    wr32(base, param_1);
    wr32(base + 4u, param_2);
    wr32(base + 8u, param_3);
    wr32(base + 12u, param_4);
}
