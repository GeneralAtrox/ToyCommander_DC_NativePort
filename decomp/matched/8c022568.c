#include "tc_rt.h"

void fn_8c022568(s32 param_1)
{
    TcArgs args = {0};

    if (param_1 >= 0 && param_1 <= 3) {
        args.r[0] = rd32(0x8c0a5b18u + ((u32)param_1 << 2));
        args.r[1] = 0x8c0a61c0u;
        args.r[2] = 0x8c0d35dcu;
        args.r[3] = 0x00019000u;
        args.s[0] = 0x00000200u;
        args.s[1] = (u32)param_1;
        (void)tc_call(0x8c032610u, &args);
    }
}
