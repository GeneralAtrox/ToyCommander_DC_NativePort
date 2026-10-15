#include "tc_rt.h"

void fn_8c052400(u32 param_1)
{
    TcArgs args = {{0}};
    u32 r13;

    r13 = param_1;
    if (r13 == 0) {
        r13 = 0x8c0fc35c;
    }
    args.r[0] = r13;
    (void)tc_call(0x8c052380, &args);
    if (rd32(r13 + 4) != 0) {
        args.r[0] = rd32(r13 + 4);
        (void)tc_call(0x8c04f102, &args);
        wr32(r13 + 4, 0);
    }
}
