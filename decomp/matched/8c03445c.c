#include "tc_rt.h"

u32 fn_8c03445c(void)
{
    u32 base = rd32(0x8c0c78a0u);
    u32 v = rd32(base + 0xacu);
    if (v == 0) {
        return 0;
    }
    TcArgs args = {{v, 0, 0, 0}, {0}};
    (void)tc_call(0x8c04f102u, &args);
    wr32(rd32(0x8c0c78a0u) + 0xacu, 0);
    wr32(rd32(0x8c0c78a0u) + 0xb8u, 0);
    return 1;
}
