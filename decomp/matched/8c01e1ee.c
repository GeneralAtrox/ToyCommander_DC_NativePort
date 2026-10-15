#include "tc_rt.h"

u32 fn_8c01e1ee(void)
{
    TcArgs args = {0};
    u32 r15 = 0x8cffe000u;

    /* sts.l PR,@-r15: PR value is not reachable through tc_rt.h, so 0 is stored here */
    r15 = r15 - 4u;
    wr32(r15, 0u);

    /* jsr @r3 -> 0x8c025c42, no argument registers */
    (void)tc_call(0x8c025c42u, &args);

    /* lds.l @r15+,PR */
    r15 = r15 + 4u;

    /* rts, with mov #0x0,r0 in the delay slot */
    return 0u;
}
