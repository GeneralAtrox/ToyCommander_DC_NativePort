#include "tc_rt.h"

u32 fn_8c04c80e(void)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0;

    if (rd32(0x8c0df500) == 2) {
        args.r[0] = 0xffffffffu;
        r0 = tc_call(0x8c081370, &args);
        if (r0 != 0 || rd32(0x8c0a757c) == 0) {
            wr32(0x8c0a757c, rd32(0x8c0a76c4) + 90000u);
        } else if (rd32(0x8c0a76c4) > rd32(0x8c0a757c)) {
            return 4;
        }
    }

    {
        TcArgs args2 = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
        r0 = tc_call(0x8c081570, &args2);
    }
    if (r0 == 0xe) {
        return 4;
    }
    return 0;
}
