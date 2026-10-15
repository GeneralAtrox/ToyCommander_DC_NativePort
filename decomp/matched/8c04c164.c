#include "tc_rt.h"

s32 fn_8c04c164(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    s32 r0;

    args.r[0] = param_1;
    r0 = (s32)tc_call(0x8c04c0a2, &args);
    if (r0 != 0) {
        return r0;
    }
    return (s32)tc_call(0x8c0b3ede, &args);
}
