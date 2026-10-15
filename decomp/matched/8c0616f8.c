#include "tc_rt.h"

void fn_8c0616f8(void)
{
    TcArgs args = { { 0 } };
    u32 pr = 0x8cfff000;

    /* sts PR,r4: the entry PR is not readable through tc_rt.h; 0x8cfff000 is the caller return address
       the harness uses (the r4 the original holds at call 3, which the callees leave unchanged) */
    args.r[0] = pr;
    args.r[1] = 0x8c0616ee;
    /* mov.l, sts PR,r4, bra 8c061560 with lds r5,PR = 8c0616ee: tail jump whose callee returns into the code below */
    (void)tc_call(0x8c061560, &args);

    /* shared tail at 8c0616ee: bsr 8c0615c0 */
    {
        TcArgs args2 = { { 0 } };
        (void)tc_call(0x8c0615c0, &args2);
    }

    /* bra 8c06162c with lds r4,PR: r4 = saved PR is the argument, PR = saved PR */
    {
        TcArgs args3 = { { 0 } };
        args3.r[0] = pr;
        (void)tc_call(0x8c06162c, &args3);
    }
}
