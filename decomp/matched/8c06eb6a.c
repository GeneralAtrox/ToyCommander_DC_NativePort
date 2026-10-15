#include "tc_rt.h"

void fn_8c06eb6a(s32 param_1, u32 param_r4)
{
    u32 r0_val;
    u32 r2;
    TcArgs args;

    if (param_1 == 0) {
        return;
    }

    /* bsr 0x8c06e994: r4 = param_r4, r5 = param_1 */
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    args.r[2] = 0;
    args.r[3] = 0;
    r0_val = tc_call(0x8c06e994, &args);

    /* mov r0,r4 */
    if (r0_val != 0) {
        r2 = rd32(r0_val + 0xc) + 1;
        wr32(r0_val + 0xc, r2);
    }
}
