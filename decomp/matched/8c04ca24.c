#include "tc_rt.h"

u32 fn_8c04ca24(u32 param_r4)
{
    /* bsr 0x8c04cc28 with r4 = param, r5 = 0, r6 = 0, r7 = 0x8c0df504.
       The original sets no FP argument registers, so fr4-fr11 stay zero. */
    TcArgs args = { { param_r4, 0, 0, 0x8c0df504 }, { 0 } };
    (void)tc_call(0x8c04cc28, &args);

    /* r0 = literal-pool value 0x8c0df504 after the call */
    return 0x8c0df504;
}
