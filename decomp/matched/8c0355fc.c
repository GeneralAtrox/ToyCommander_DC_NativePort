#include "tc_rt.h"

void fn_8c0355fc(s32 param_2)
{
    TcArgs args = {0};
    u32 addr;
    u32 count;

    args.r[0] = (u32)param_2;
    args.r[1] = 744u;
    (void)tc_call(0x8c04eed8u, &args);

    addr = (u32)param_2;
    count = 31u;
    do {
        count = count - 1u;
        wrf32(addr + 0x14u, 1.0f);
        addr = addr + 0x18u;
    } while (count != 0u);
}
