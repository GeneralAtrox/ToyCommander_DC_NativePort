#include "tc_rt.h"

void fn_8c01c630(u32 param_r4)
{
    TcArgs args = {0};
    u32 result;

    /* 8c01c630: sts.l PR,@-r15 and the matching lds.l @r15+,PR at 8c01c63e
     * are not modeled: the saved PR is the caller's return address, which
     * the harness owns, and the slot is popped again before the tail call. */

    /* 8c01c632: bsr 0x8c01ca2c, r4 passed through unchanged */
    args.r[0] = param_r4;
    result = tc_call(0x8c01ca2c, &args);

    /* 8c01c636..8c01c63e: r4 = -1, r5 = r0, jmp 0x8c01f846 (tail call) */
    args.r[0] = 0xffffffffu;
    args.r[1] = result;
    (void)tc_call(0x8c01f846, &args);
    return;
}
