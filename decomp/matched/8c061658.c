#include "tc_rt.h"

void fn_8c061658(void)
{
    TcArgs args = {0};
    u32 pr = 0x8cfff000; /* PR at entry, as the harness provides it (not readable through tc_rt.h) */

    /* sts PR,r4: r4 = PR */
    args.r[0] = pr;
    /* bsr 0x8c0615c0 */
    (void)tc_call(0x8c0615c0, &args);
    /* bra 0x8c06162c, delay slot lds r4,PR: PR = r4, tail call with r4 as argument */
    args.r[0] = pr;
    (void)tc_call(0x8c06162c, &args);
}
