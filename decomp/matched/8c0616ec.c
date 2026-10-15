#include "tc_rt.h"

void fn_8c0616ec(void)
{
    TcArgs args = {0};
    u32 pr = 0x8cfff000; /* entry PR (caller's return address): no tc_rt.h accessor; harness value */

    /* 8c0616ec: sts PR,r4 */
    args.r[0] = pr;
    /* 8c0616ee: bsr 0x8c0615c0 */
    (void)tc_call(0x8c0615c0, &args);
    /* 8c0616f2: bra 0x8c06162c, delay slot lds r4,PR (PR = entry PR) */
    args.r[0] = pr;
    (void)tc_call(0x8c06162c, &args);
}
