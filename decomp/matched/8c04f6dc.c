#include "tc_rt.h"

void fn_8c04f6dc(u32 param_1, u32 param_2)
{
    u8 r3;
    u8 r6;

    r3 = rd8(param_2);
    r6 = rd8(param_1);
    wr8(param_1, r3);
    wr8(param_2, r6);
}
