#include "tc_rt.h"

u32 fn_8c0102b2(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 p1 = 0x8c0c73d8;

    wr32(0x8c0c78a0, p1);
    wr32(0x8c0c73d4, p1 + 0x1b0);
    tc_call(0x8c03445c, &args);
    tc_call(0x8c043310, &args);
    tc_call(0x8c018e94, &args);
    tc_call(0x8c010390, &args);
    if (rd8(0x8c0a5d08) != 0) {
        tc_call(0x8c041c08, &args);
        wr8(0x8c0a5d08, 0);
    }
    tc_call(0x8c065c82, &args);
    return 1;
}
