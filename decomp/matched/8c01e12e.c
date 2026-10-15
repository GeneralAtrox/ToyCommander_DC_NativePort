#include "tc_rt.h"

u32 fn_8c01e12e(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};

    /* sts.l PR,@-r15 */
    wr32(0x8cffe000u - 4u, 0u);
    /* jsr @r3 ; nop : call 8c0230ba */
    (void)tc_call(0x8c0230bau, &args);
    /* lds.l @r15+,PR ; rts ; mov #0,r0 */
    return 0;
}
