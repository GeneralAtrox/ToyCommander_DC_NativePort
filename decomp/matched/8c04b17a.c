#include "tc_rt.h"

void fn_8c04b17a(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 slot;
    u32 value;
    s32 i;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    if (rd16(base + 8) != 0) {
        if ((s32)rd32(base + 0x74) > 0) {
            i = 0;
            do {
                slot = base + 0x7c + (u32)i * 4u;
                value = rd32(slot);
                if (value != 0xffffffffu) {
                    args.r[0] = value;
                    (void)tc_call(0x8c04ad22u, &args);
                    wr32(slot, 0xffffffffu);
                }
                i = i + 1;
            } while (i < (s32)rd32(base + 0x74));
        }
    }

    args.r[0] = base;
    args.r[1] = 156u;
    (void)tc_call(0x8c04eed8u, &args);
    return;
}
