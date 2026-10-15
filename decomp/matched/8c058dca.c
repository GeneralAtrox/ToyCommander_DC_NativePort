#include "tc_rt.h"

void fn_8c058dca(s32 param_1)
{
    TcArgs args = {0};
    u32 frame;
    u32 result;
    u32 r13;
    u32 slot;
    u32 v;

    frame = 0x8cffdfec;
    wr32(frame, (u32)param_1);

    args.r[0] = (u32)param_1;
    args.r[1] = 0x70000008;
    result = tc_call(0x8c077ab2, &args);
    if (result != 0) {
        wr32(result + 0x5a8, 0);
    }

    r13 = rd32(0x8c0fcf48);
    if (r13 == 0 || r13 == 0x8c0fcf10) {
        return;
    }

    args.r[0] = rd32(r13 + 0x24);
    tc_call(0x8c0566da, &args);

    args.r[0] = rd32(0x8c0fcf48);
    tc_call(0x8c04f102, &args);

    wr32(0x8c0fcf48, 0);
    args.r[0] = 0x8c0fcf10;
    tc_call(0x8c054cfc, &args);

    wr32(0x8c0a7c08, 0);
    slot = rd32(frame);
    v = rd32(slot + 0x60);
    wr32(slot + 0x60, v & 0xfffffffdu);
}
