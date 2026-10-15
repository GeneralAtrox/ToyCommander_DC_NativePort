#include "tc_rt.h"

u32 fn_8c039990(u32 param_1, u32 param_2)
{
    s32 count = (s32)rd32(param_2);
    u32 p = param_1;

    if (count > 0) {
        do {
            count = count - 1;
            wr32(p, 0);
            p += 4;
        } while (count > 0);
    }
    return p;
}
