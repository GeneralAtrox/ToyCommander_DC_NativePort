#include "tc_rt.h"

static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    return tc_call(target, &args);
}

u32 fn_8c04ec28(u32 param_1, u32 param_2)
{
    u32 iVar2;
    u32 iVar3;
    u32 uVar1;

    if (rd32(0x8c0dfa38) != 0) {
        return call_r(0x8c04e74a, param_1, param_2, 0);
    }
    iVar2 = call_r(0x8c04d07a, param_1, 0, 0);
    if (iVar2 == 0) {
        return 0;
    }
    iVar3 = call_r(0x8c04cf18, param_1, 0, 0);
    if (iVar3 == 0) {
        return 0;
    }
    uVar1 = call_r(0x8c04cfac, iVar3, param_2, iVar2);
    if (rd32(0x8c0a7588) != 0) {
        call_r(0x8c04e50e, iVar3, 0, 0);
        wr32(0x8c0a7588, 0);
    } else if (iVar3 != 0) {
        if (rd32(0x8c0a758c) == 0) {
            call_r(0x8c04f854, iVar3, 0, 0);
        } else {
            call_r(0x8c04d9de, iVar3, 0, 0);
        }
    }
    return uVar1;
}
