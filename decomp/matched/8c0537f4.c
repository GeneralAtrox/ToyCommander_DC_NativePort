#include "tc_rt.h"

void fn_8c0537f4(void)
{
    TcArgs args = {0};
    u32 r13;

    wr32(0x8c0dfc5c, 0);
    (void)tc_call(0x8c05670c, &args);
    r13 = rd32(0x8c0fc450);
    if (r13 != 0) {
        (void)tc_call(r13, &args);
    }
    (void)tc_call(rd32(0x8c0fc45c), &args);
}
