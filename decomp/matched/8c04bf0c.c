#include "tc_rt.h"

void fn_8c04bf0c(u32 param_r4)
{
    TcArgs args = {{param_r4, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r13;

    r13 = tc_call(0x8c04b1e0, &args);
    if (r13 == 0) {
        return;
    }
    if (rd16(r13 + 8) == 2) {
        wr16(r13 + 8, (u16)1);
    }
}
