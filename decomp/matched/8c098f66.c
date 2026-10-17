#include "tc_rt.h"

void fn_8c098f66(void)
{
    TcArgs a = {0};
    u32 r13 = 0x8c0b023cu;
    u32 r14 = rd32(r13);
    u32 r2;

    if (r14 != 0) {
        r2 = rd32(r14);
        if (r2 != 0) {
            a.r[0] = rd32(r14);
            (void)tc_call(0x8c04c1beu, &a);
        }
        a.r[0] = rd32(r13);
        (void)tc_call(0x8c04c1beu, &a);
    }
    wr32(r13, 0u);
}
