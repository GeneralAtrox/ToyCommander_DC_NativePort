#include "tc_rt.h"

void fn_8c01a4ce(s32 param_1)
{
    u32 base;
    s32 count;
    u32 ptr;
    TcArgs args = {0};

    base = (u32)param_1;
    count = (s32)rd32(base + 0x88);
    if (count == 0) {
        return;
    }
    ptr = rd32(base + 0x8c);
    if (count <= 0) {
        return;
    }
    do {
        args.r[0] = base;
        args.r[1] = rd32(ptr);
        ptr += 4;
        (void)tc_call(0x8c01a180, &args);
        count -= 1;
    } while (count > 0);
}
