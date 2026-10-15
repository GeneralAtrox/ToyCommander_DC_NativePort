#include "tc_rt.h"

u32 fn_8c066b9a(s32 param_1)
{
    u32 r13 = rd32(0x8c0fd7c4u);
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    if (r13 == 0) {
        return 0x8c0a0e58u;
    }
    if (param_1 < 0) {
        return 0x8c0a0e58u;
    }
    if (param_1 >= 4) {
        return 0x8c0a0e58u;
    }

    args.r[0] = (u32)param_1;
    return tc_call(r13, &args);
}
