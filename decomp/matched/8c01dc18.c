#include "tc_rt.h"

u32 fn_8c01dc18(void)
{
    TcArgs args = {0};

    /* sts.l PR,@-r15 is not reproduced: PR is not readable from C */
    /* jsr @r3 (r3 = 0x8c0226b2); the call takes no arguments */
    (void)tc_call(0x8c0226b2u, &args);
    /* lds.l @r15+,PR; rts; mov #0,r0 */
    return 0;
}
