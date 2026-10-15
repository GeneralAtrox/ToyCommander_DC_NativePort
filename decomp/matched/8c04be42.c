#include "tc_rt.h"

void fn_8c04be42(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 i;
    s32 n;
    u32 v;
    TcArgs args = {0};

    if (rd16(p + 0x8u) == 1) {
        n = (s32)rd32(p + 0x74u);
        i = 0;
        if (n > 0) {
            do {
                u32 slot = p + 0x7cu + i * 4u;
                v = rd32(slot);
                if (v != 0xffffffffu) {
                    args.r[0] = v;
                    (void)tc_call(0x8c04ad22u, &args);
                    wr32(slot, 0xffffffffu);
                }
                n = (s32)rd32(p + 0x74u);
                i = i + 1;
            } while ((s32)i < n);
        }
        wr16(p + 0x8u, (u16)2);
    }
}
