#include "tc_rt.h"

void fn_8c02360a(s32 param_1)
{
    const u32 flag_addr = 0x8c0a5a6cu;
    const u32 cur_addr = 0x8c0a5abcu;
    const u32 zero_addr = 0x8c0a5ac0u;
    TcArgs args = {{0x11u, 7u, zero_addr, 0u}, {0}};
    u32 cur;

    wr32(flag_addr, rd32(flag_addr) & 0xffffffbfu);
    cur = rd32(cur_addr);
    if (cur != (u32)param_1) {
        wr32(zero_addr, 0u);
    }
    wr32(cur_addr, (u32)param_1);
    (void)tc_call(0x8c0234dau, &args);
    return;
}
