#include "tc_rt.h"

void fn_8c021b68(s32 param_2, s32 param_3)
{
    TcArgs args;
    u32 iVar1;
    u32 uVar2;

    if (param_2 == 0 || param_3 == 0) {
        return;
    }

    args.r[0] = (u32)param_2;
    args.r[1] = (u32)param_3;
    args.r[2] = 0;
    args.r[3] = 0;
    iVar1 = tc_call(0x8c018bd0u, &args);

    if (rd32(0x8c0a7304u) != 0) {
        return;
    }

    args.r[0] = (u32)param_3;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    uVar2 = tc_call(0x8c040ff2u, &args);

    args.r[0] = uVar2;
    args.r[1] = iVar1 + 0x24u;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    /* Stack words at the call: @(0,r15) = 1, @(4,r15) = param_3,
       @(8,r15) = iVar1 + 0x24, @(12,r15) = 0.0f. s[4] is the saved PR slot
       and s[5..7] are the caller's words; neither is stored by this function. */
    args.s[0] = 1u;
    args.s[1] = (u32)param_3;
    args.s[2] = iVar1 + 0x24u;
    args.s[3] = 0u;
    (void)tc_call(0x8c04ba3au, &args);
}
