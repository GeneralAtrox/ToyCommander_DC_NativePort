#include "tc_rt.h"

void fn_8c0573dc(void)
{
    TcArgs args = {0};
    u32 flag;
    u32 pending;

    flag = rd32(0x8c0a7bcc);
    if (flag != 0) {
        args.r[0] = 1;
        (void)tc_call(0x8c054d9e, &args);
        pending = rd32(0x8c0a7a00);
        if (pending != 0) {
            args.r[0] = pending;
            (void)tc_call(0x8c04f102, &args);
            wr32(0x8c0a7a00, 0);
        }
        wr32(0x8c0a7bcc, 0);
    }
}
