#include "tc_rt.h"

void fn_8c026570(u32 param_1, s32 param_2)
{
    u32 p = param_1;
    s32 n = param_2;
    u32 v;

    if (!(n > 0)) {
        return;
    }
    do {
        v = rd32(p);
        n = n - 1;
        v = v + param_1;
        wr32(p, v);
        p = p + 4;
    } while (n > 0);
}
