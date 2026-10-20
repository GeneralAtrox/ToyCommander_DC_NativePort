#include "tc_rt.h"

void fn_8c061a98(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {0};

    /* sts.l PR,@-r15 and lds.l @r15+,PR are not modelled: the runtime gives no
     * access to r15 or PR, and the net effect on PR is nothing. */

    /* mov r4,r7; bsr 0x8c061ac8 with delay slot mov r5,r4 */
    args.r[0] = param_2;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = param_1;
    tc_call(0x8c061ac8, &args);

    /* bsr 0x8c061abc with delay slot mov r7,r4 */
    args.r[0] = param_2;
    tc_call(0x8c061abc, &args);

    /* bra 0x8c061ad4 (tail call) with delay slot mov r6,r4 */
    args.r[0] = param_3;
    tc_call(0x8c061ad4, &args);
}
