#include "tc_rt.h"

/* FAIL fixture: the call to 8c061abc in the tail that 8c061a60 returns into (PR = 8c061aa0) is missing. */
void fn_8c061aac(u32 param_1, u32 param_2, u32 param_r6)
{
    TcArgs args = {0};

    args.r[0] = param_2;
    (void)tc_call(0x8c061a60u, &args);
    (void)param_1;
    args.r[0] = param_r6;
    (void)tc_call(0x8c061ad4u, &args);
}
