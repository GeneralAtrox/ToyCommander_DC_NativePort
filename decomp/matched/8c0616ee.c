#include "tc_rt.h"

void fn_8c0616ee(u32 param_r4)
{
    TcArgs args0 = {0};
    TcArgs args1 = {0};

    /* 8c0616ee: bsr 0x8c0615c0 (r4 still holds the parameter) */
    args0.r[0] = param_r4;
    (void)tc_call(0x8c0615c0u, &args0);

    /* 8c0616f2: bra 0x8c06162c, delay slot lds r4,PR (PR only; r4 passes through) */
    args1.r[0] = param_r4;
    (void)tc_call(0x8c06162cu, &args1);
}
