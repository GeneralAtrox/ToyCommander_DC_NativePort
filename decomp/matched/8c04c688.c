#include "tc_rt.h"

static u32 call_r4(u32 target, u32 arg)
{
    TcArgs args = { { 0 }, { 0 }, { 0 }, { 0 } };
    args.r[0] = arg;
    return tc_call(target, &args);
}

u32 fn_8c04c688(void)
{
    s32 i = 0;
    u32 wp = 0x8c0df1c4;
    u32 rp = 0x8c0df1c4;
    s32 count = (s32)rd32(0x8c0df1e8);

    if (count > 0) {
        do {
            u32 v = rd32(rp);
            rp += 4;
            if (v != 0) {
                if (rd32(0x8c0a7788) == 2) {
                    call_r4(0x8c058d26, v);
                }
                call_r4(0x8c04f102, v);
            }
            i += 1;
            wr32(wp, 0);
            wp += 4;
            count = (s32)rd32(0x8c0df1e8);
        } while (i < count);
    }

    wr32(0x8c0df1e8, 0);
    return 0;
}
