#include "tc_rt.h"

void fn_8c016482(void)
{
    TcArgs args = {{0x40000011u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r0;
    u32 r2;
    u32 r3;

    r0 = tc_call(0x8c040e98u, &args);
    wr32(0x8c0c6c84u, r0);
    if (r0 != 0u) {
        r3 = rd32(r0 + 0x4u);
        wr32(0x8c0c6c8cu, r3);
        r2 = rd32(0x8c0c6c84u);
        r3 = rd32(r2 + 0x24u);
        wr32(0x8c0c6c90u, r3);
    }
}
