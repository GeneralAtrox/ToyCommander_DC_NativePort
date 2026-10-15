#include "tc_rt.h"

void fn_8c038248(u32 param_2)
{
    TcArgs args = {0};
    u32 r5;

    r5 = rd32(param_2 + 0x10c);
    if (rd32(r5 + 0xd0) != 0) {
        return;
    }
    args.r[0] = param_2;
    args.r[1] = r5;
    tc_call(0x8c038008, &args);
}
