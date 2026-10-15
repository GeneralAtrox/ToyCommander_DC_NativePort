#include "tc_rt.h"

void fn_8c026f80(void)
{
    TcArgs args = {0};
    u32 saved_a;
    u32 saved_b;

    if (rd8(0x8c0a5d08) == 0) {
        return;
    }

    saved_a = rd32(0x8c0c73d4);
    saved_b = rd32(0x8c0c78a0);
    wr32(0x8c0c73d4, 0x8c0c7588);
    wr32(0x8c0c78a0, 0x8c0c73d8);
    (void)tc_call(0x8c041c08, &args);
    wr8(0x8c0a5d08, 0);
    wr32(0x8c0c73d4, saved_a);
    wr32(0x8c0c78a0, saved_b);
}
