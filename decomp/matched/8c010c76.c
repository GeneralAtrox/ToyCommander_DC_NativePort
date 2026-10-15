#include "tc_rt.h"

u32 fn_8c010c76(s32 param_1, s32 param_2)
{
    u32 base = (u32)param_1;
    u32 flags = rd32(base + 100);
    u32 obj;
    u32 r7;
    u32 value;

    if ((flags & 2) != 0) {
        return 0;
    }
    obj = rd32(base + 268);
    if ((flags & 0x8000) != 0) {
        r7 = 0x8000;
        value = rd32(obj + 404) + (u32)param_2;
    } else {
        wr32(base + 100, flags | 0x8000);
        r7 = 0x8c0a76c4;
        wr32(obj + 400, rd32(0x8c0a76c4));
        value = rd32(0x8c0a76c4) + (u32)param_2;
    }
    wr32(obj + 404, value);
    {
        TcArgs args = {{base, (u32)param_2, obj, r7}, {0.0f}};
        (void)tc_call(0x8c04977c, &args);
    }
    return 1;
}
