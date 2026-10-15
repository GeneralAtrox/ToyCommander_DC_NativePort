#include "tc_rt.h"

u32 fn_8c0446e4(s32 param_1)
{
    TcArgs a_call = {0};
    TcArgs a_indirect = {0};
    TcArgs a_efa8 = {0};
    TcArgs a_686 = {0};
    /* r12 = r15 after two pushes, the PR push and add #-0x18 (r15 = 0x8cffe000 at entry) */
    u32 frame = 0x8cffdfdc;
    u32 guest = (u32)param_1;
    u32 target;
    s32 iVar1;

    a_call.r[0] = frame;
    a_call.r[1] = guest;
    iVar1 = (s32)tc_call(0x8c0437cc, &a_call);

    if (iVar1 == 0) {
        target = rd32(guest + 0x58);
        a_indirect.r[0] = guest;
        a_indirect.r[1] = guest;
        (void)tc_call(target, &a_indirect);
        wr32(guest + 0x8, 0xffffffffu);
        return 0;
    }

    a_efa8.r[0] = guest + 0x24;
    a_efa8.r[1] = rd32(guest + 0x20);
    a_efa8.r[2] = 0x30;
    (void)tc_call(0x8c04efa8, &a_efa8);

    a_686.r[0] = frame;
    a_686.r[1] = guest;
    a_686.r[2] = 0x30;
    (void)tc_call(0x8c044686, &a_686);
    return 1;
}
