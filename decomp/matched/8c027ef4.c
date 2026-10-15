#include "tc_rt.h"

void fn_8c027ef4(void)
{
    TcArgs args = {0};
    u32 r0;

    r0 = tc_call(0x8c0b0758u, &args);
    if (r0 == 0) {
        wr32(0x8c0a5e68u, 4);
        wr32(0x8c0d220cu, 4);
        wr32(0x8c0a5e6cu, 4);
        wr32(0x8c0d2210u, 4);
        wr32(0x8c0a5e70u, 4);
        wr32(0x8c0d2214u, 4);
        wr32(0x8c0a5e74u, 4);
        wr32(0x8c0d2218u, 4);
    } else {
        wr32(0x8c0a5e68u, 0x12);
        wr32(0x8c0d220cu, 0x12);
        wr32(0x8c0a5e70u, 0x12);
        wr32(0x8c0d2214u, 0x12);
        wr32(0x8c0a5e6cu, 0x22);
        wr32(0x8c0d2210u, 0x22);
        wr32(0x8c0a5e74u, 0x22);
        wr32(0x8c0d2218u, 0x22);
    }
}
