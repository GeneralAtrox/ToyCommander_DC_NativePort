#include "tc_rt.h"

void fn_8c019e36(void)
{
    TcArgs args = {0};
    u32 value;

    (void)tc_call(0x8c04bf54u, &args);

    if (rd32(0x8c0a7788u) == 2u) {
        TcArgs args2 = {0};
        args2.r[0] = 2u;
        (void)tc_call(0x8c04c048u, &args2);
    }

    wr8(0x8c0a4131u, 1u);
    value = rd32(0x8c0a4110u);
    value = value & 0xfffffbffu;
    wr32(0x8c0a4110u, value);

    (void)tc_call(0x8c019e0eu, &args);
}
