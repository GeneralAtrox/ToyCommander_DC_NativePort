#include "tc_rt.h"

s32 fn_8c099098(s32 param_1, u32 param_r4)
{
    TcArgs a = {0};
    u32 iVar1;
    s32 iVar2;

    /* bsr 0x8c098fac (r4 = param_r4, r5 = param_1) */
    a.r[0] = param_r4;
    a.r[1] = (u32)param_1;
    iVar1 = tc_call(0x8c098fac, &a);
    if (iVar1 == 0) {
        return 0;
    }

    /* jsr 0x8c08ec6c (r4 = iVar1, r5 = param_1) */
    a.r[0] = iVar1;
    a.r[1] = (u32)param_1;
    iVar2 = (s32)tc_call(0x8c08ec6c, &a);
    if (iVar2 >= 0) {
        if (param_1 == 0) {
            return (s32)iVar1;
        }
        /* jsr 0x8c08ebdc (r4 = iVar1, r5 = param_1) */
        a.r[0] = iVar1;
        a.r[1] = (u32)param_1;
        tc_call(0x8c08ebdc, &a);
        return (s32)iVar1;
    }

    /* bsr 0x8c099044 (r4 = iVar1) */
    a.r[0] = iVar1;
    tc_call(0x8c099044, &a);
    return 0;
}
