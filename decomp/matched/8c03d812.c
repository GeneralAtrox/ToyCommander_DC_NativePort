#include "tc_rt.h"

void fn_8c03d812(void)
{
    u32 ptr = 0x8c0d5904u;
    s32 count = 4;
    TcArgs args = {{0}};

    do {
        args.r[0] = rd32(ptr + 0x220u);
        (void)tc_call(0x8c066598u, &args);
        ptr += 620u;
        args.r[0] = rd32(ptr + 0x220u);
        (void)tc_call(0x8c066598u, &args);
        count -= 2;
        ptr += 620u;
    } while (count > 0);
}
