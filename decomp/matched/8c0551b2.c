#include "tc_rt.h"

void fn_8c0551b2(u32 param_1, u32 param_r5)
{
    TcArgs args = {{0}};
    u8 b;

    args.r[0] = param_1;
    args.r[1] = param_r5;
    tc_call(0x8c05514cu, &args);

    b = rd8(param_1);
    wr8(param_1, (u8)(b | 0x02u));

    b = rd8(param_1 + 7u);
    wr8(param_1 + 7u, (u8)((b & 0x1fu) | 0xe0u));

    b = rd8(param_1 + 9u);
    wr8(param_1 + 9u, (u8)(b & 0x9fu));
}
