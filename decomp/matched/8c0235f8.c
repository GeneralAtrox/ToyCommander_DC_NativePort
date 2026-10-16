#include "tc_rt.h"

s32 fn_8c0235f8(void)
{
    TcArgs args = { { 1, 0, 0, 0 }, { 0 } };

    args.r[1] = rd32(0x8c0a5a90);
    args.r[2] = 0x8c0a5b54;
    return (s32)tc_call(0x8c0234da, &args);
}
