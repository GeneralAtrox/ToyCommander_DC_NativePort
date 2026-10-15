#include "tc_rt.h"

u32 fn_8c01dc26(void)
{
    TcArgs args = {0};

    /* sts.l PR,@-r15 is not modeled: PR is not visible through tc_rt.h, and
       the matching lds.l @r15+,PR restores it, so the slot is transient. */

    /* mov.l 0x8c01dcbc,r3 ; jsr @r3 ; nop: call 0x8c0226f4 with no argument registers */
    (void)tc_call(0x8c0226f4u, &args);

    /* mov #0x0,r0 in the rts delay slot */
    return 0;
}
