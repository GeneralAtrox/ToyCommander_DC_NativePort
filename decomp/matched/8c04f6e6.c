#include "tc_rt.h"

void fn_8c04f6e6(u32 param_1, u32 param_2)
{
    u16 r3;
    u16 r6;

    r3 = rd16(param_2);
    r6 = rd16(param_1);
    wr16(param_1, r3);
    wr16(param_2, r6);
}
