#include "tc_rt.h"

u32 fn_8c04d37c(void)
{
    TcArgs args = {0};
    u32 result;

    args.r[1] = rd32(0x8c0df820u);
    result = tc_call(0x8c0b3092u, &args);
    if (result == 0) {
        return rd32(rd32(0x8c0df820u));
    }
    return 0;
}
