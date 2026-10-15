#include "tc_rt.h"

void fn_8c040bc8(void)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 value;

    if (rd32(0x8c0a72fc) == 2) {
        value = rd32(0x8c0d63bc) + 0x10;
        wr32(0x8c0d63c0, value);
        args.r[0] = 0;
        tc_call(0x8c03d84c, &args);
        wr32(0x8c0a7300, 0);
    }
}
