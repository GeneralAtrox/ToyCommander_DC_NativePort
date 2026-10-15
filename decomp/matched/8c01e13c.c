#include "tc_rt.h"

u32 fn_8c01e13c(void)
{
    TcArgs args = {0};

    /* sts.l PR,@-r15 is not reproduced: PR is not exposed by the runtime.
     * jsr @r3 with r3 = 0x8c0230c0 (literal at 0x8c01e39c). */
    tc_call(0x8c0230c0u, &args);

    /* lds.l @r15+,PR and rts; the delay slot mov #0,r0 sets the return value. */
    return 0;
}
