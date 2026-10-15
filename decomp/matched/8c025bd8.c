#include "tc_rt.h"

void fn_8c025bd8(void)
{
    TcArgs args = {{0}, {0}};
    u32 flags;
    u32 addr;
    u32 count;

    tc_call(0x8c052196u, &args);

    flags = rd32(0x8c0a4110u) & 0xfffffffbu;
    wr32(0x8c0a4110u, flags);
    if ((flags & 0x8u) != 0) {
        tc_call(0x8c026f80u, &args);
        tc_call(0x8c041602u, &args);
        wr32(0x8c0a4110u, rd32(0x8c0a4110u) & 0xfffffff7u);
    }

    if (rd32(0x8c0a5ac4u) == 0) {
        count = 0;
        addr = 0x8c0d5904u;
        do {
            count += 2;
            wr32(addr, rd32(addr) & 0xfffffff4u);
            addr += 620u;
            wr32(addr, rd32(addr) & 0xfffffff4u);
            addr += 620u;
        } while (count < 4u);
    }

    if (rd32(0x8c0a72fcu) == 2u) {
        wr32(0x8c0a72fcu, 0u);
    }
}
