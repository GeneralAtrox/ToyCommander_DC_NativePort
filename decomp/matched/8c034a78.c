#include "tc_rt.h"

u32 fn_8c034a78(s32 param_1)
{
    TcArgs args = {0};
    u32 r13 = (u32)param_1;
    u32 i;

    if (r13 == 0) {
        for (i = 0; i < 5; i++) {
            wr8(0x8c0d5420 + i, rd8(0x8c09fb4c + i));
        }
    } else {
        if (r13 == 0xffffffff) {
            r13 = rd32(0x8c0a72bc);
        }
        args.r[0] = 0x8c0d5420;
        args.s[0] = 0x8c09fb54;
        args.s[1] = r13;
        tc_call(0x8c06829c, &args);
    }
    return 0x8c0d5420;
}
