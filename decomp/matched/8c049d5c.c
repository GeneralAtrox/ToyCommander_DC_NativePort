#include "tc_rt.h"

void fn_8c049d5c(void)
{
    TcArgs args = {0};
    u32 flag = rd32(0x8c0d9044);

    if (flag != 0) {
        (void)tc_call(0x8c049cd6, &args);
        wr32(0x8c0d904c, 0);
        wr32(0x8c0d9044, 0);
    }
}
