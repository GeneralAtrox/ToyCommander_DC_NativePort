#include "tc_rt.h"

void fn_8c03828c(u32 param_2)
{
    TcArgs args;
    u32 obj;
    s32 g;
    u32 slot;

    obj = rd32(param_2 + 0x10c);
    if (rd32(obj + 0x144) != 0 && (rd32(param_2 + 0x64) & 1) != 0) {
        g = (s32)rd32(0x8c0a72f8);
        if (g >= 0) {
            slot = 0x8c0d5904 + (u32)g * 620;
            if (rd32(slot + 0x94) == 0 && rd32(slot + 0x84) == param_2 && rd32(obj + 0x2b8) == 0) {
                return;
            }
        }
    }

    args.r[0] = param_2;
    tc_call(0x8c03a42e, &args);

    args.r[0] = param_2;
    sh4_set_fr(12, sh4_fr(12));
    sh4_set_fr(13, sh4_fr(13));
    sh4_set_fr(14, sh4_fr(14));
    tc_call(0x8c038008, &args);
    return;
}
