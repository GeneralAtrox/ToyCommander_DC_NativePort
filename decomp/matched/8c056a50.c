#include "tc_rt.h"

u32 fn_8c056a50(u32 param_1, u32 param_2, s32 param_3)
{
    u32 uVar1;
    u32 uVar4;
    u32 p;
    u32 entry;
    u32 result;
    u32 pv;
    u32 flag;
    u32 frame;
    s32 counter;

    frame = 0x8cffe000u;

    uVar1 = rd32(0x8c0a7874u);
    if (uVar1 == 2 && param_3 != 0) {
        uVar1 = 0;
    }
    if (uVar1 == 2) {
        wr32(0x8c0a7790u, 0);
    }
    else {
        wr32(0x8c0a7790u, 1);
    }

    p = rd32(0x8c0a77f0u);
    uVar4 = ((rd32(p) & 0x4000u) != 0) ? 1u : 0u;
    flag = (uVar4 == 0) ? 1u : 0u;
    wr32(frame - 28u, flag);

    entry = 0x8c0a7880u;
    counter = 0x11;
    do {
        if (rd32(entry + 0xcu) == uVar1 &&
            rd32(entry + 0x4u) == param_1 &&
            rd32(entry + 0x8u) == param_2 &&
            (uVar1 == 1u || rd32(entry + 0x10u) == uVar4)) {
            pv = rd32(p);
            result = rd32(entry);
            if ((pv & 0x7c0000u) != 0) {
                if (result == 0x36u || result == 0x3au || result == 0x32u) {
                    result |= 0x40u;
                }
            }
            if ((pv & 0x800000u) != 0 && flag != 0) {
                result &= 0xfffffff7u;
            }
            return result;
        }
        counter -= 1;
        entry += 0x14u;
    } while (counter > 0);

    return 0xffffffffu;
}
