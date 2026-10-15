#include "tc_rt.h"

void fn_8c0205ac(s32 param_1, s32 param_2, s32 param_3)
{
    u32 a;
    u32 b;
    u32 entry;
    u32 flags;
    u32 result;
    TcArgs args = {{0, 0, 0, 0}, {0}};

    if (param_1 == 0 || param_2 == 0 || param_3 == 0) {
        return;
    }
    a = (u32)param_1;
    b = (u32)param_2;
    if (a == 0xffffffffu) {
        a = rd32(0x8c0a72bcu);
    }
    entry = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + ((a - 1u) << 2));
    if ((s32)rd32(rd32(entry + 256u)) < 2) {
        return;
    }
    if ((rd32(entry + 600u) & 1u) == 0) {
        return;
    }
    if (b == 0xffffffffu) {
        b = rd32(entry + 596u);
    }
    args.r[0] = b;
    args.r[1] = (u32)param_3;
    result = tc_call(0x8c048a28u, &args);
    if (result == 0xffffffffu) {
        return;
    }
    flags = rd32(entry + 600u);
    args.r[0] = a;
    args.r[1] = b;
    args.r[2] = result;
    if ((flags & 4u) != 0) {
        args.r[3] = flags & 2u;
        (void)tc_call(0x8c04916au, &args);
        return;
    }
    (void)tc_call(0x8c049548u, &args);
}
