#include "tc_rt.h"

void fn_8c0366bc(u32 param_1)
{
    TcArgs args = {{0}};
    u32 r13_entry;

    /* mov.l r13,@-r15 : save r13 at r15-4 (r15 = 0x8cffe000 at entry) */
    r13_entry = sh4_r(13);
    wr32(0x8cffdffc, r13_entry);
    /* sts.l PR,@-r15 : saves the caller's PR at 0x8cffdff8; PR has no accessor in tc_rt.h */

    /* bsr 0x8c035bb8, delay slot mov r4,r13 (r4 is still param_1) */
    args.r[0] = param_1;
    (void)tc_call(0x8c035bb8, &args);

    /* lds.l @r15+,PR ; mov r13,r4 ; bra 0x8c0360ce, delay slot mov.l @r15+,r13 (r13 restored to entry value) */
    args.r[0] = param_1;
    (void)tc_call(0x8c0360ce, &args);
}
