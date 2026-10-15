#include "tc_rt.h"

void fn_8c063182(u32 param_1, u32 param_r5)
{
    TcArgs args = { { 0 }, { 0 } };

    /* bsr 0x8c062310: r4 = param_1, r5 = param_r5 (r4/r5 unchanged in the delay slot) */
    args.r[0] = param_1;
    args.r[1] = param_r5;
    (void)tc_call(0x8c062310, &args);

    /* bra 0x8c062e1e: r4 = r5 = param_1 */
    args.r[0] = param_1;
    args.r[1] = param_1;
    (void)tc_call(0x8c062e1e, &args);
}
