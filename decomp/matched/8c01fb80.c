#include "tc_rt.h"

void fn_8c01fb80(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r12 = (u32)param_2;
    u32 r13;
    u32 obj;
    u32 iVar1;
    u32 val;
    TcArgs args = {{0}, {0}};

    if (r4 == 0) {
        return;
    }
    if (r12 == 0) {
        return;
    }
    if (r4 == 0xFFFFFFFFu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r13 = (r4 - 1) << 2;
    obj = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r13);
    val = rd32(rd32(obj + 256u));
    if ((s32)val < 7) {
        return;
    }
    if ((s32)r12 <= 0) {
        return;
    }
    iVar1 = rd32(obj + 268u);
    args.r[0] = obj;
    args.r[1] = r12;
    (void)tc_call(0x8c049704u, &args);
    wr32(iVar1 + 256u, rd32(iVar1 + 256u) - r12);
    wr32(obj + 100u, rd32(obj + 100u) | 0x4000u);
    wr32(obj, rd32(0x8c0a76c4u));
}
