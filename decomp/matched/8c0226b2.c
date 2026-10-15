#include "tc_rt.h"

void fn_8c0226b2(void)
{
    s32 count;
    u32 entry;
    u32 table;
    u32 index;

    count = (s32)rd32(0x8c0a5a98u);
    entry = 0x8c0c864cu;
    table = 0x8c0d35dcu;
    while (count > 0) {
        TcArgs args = { { 0, 0, 0, 0 }, { 0 } };

        index = rd32(entry);
        args.r[0] = 0;
        args.r[1] = rd32(table + (index << 2));
        (void)tc_call(0x8c0531a0u, &args);
        count = count - 1;
        entry = entry + 0x2cu;
    }
    wr32(0x8c0a5a98u, 0);
    wr32(0x8c0a5aa8u, 0);
    {
        TcArgs args = { { 0, 0, 0, 0 }, { 0 } };

        (void)tc_call(0x8c0488b8u, &args);
    }
}
