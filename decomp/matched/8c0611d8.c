#include "tc_rt.h"

void fn_8c0611d8(u32 param_r4)
{
    u32 r0 = 0, r1 = 0, t = 0;
    (void)r0; (void)r1; (void)t;
    /* 8c0611d8  sts fpscr,r1 */
    r1 = sh4_sts_fpscr();
    /* 8c0611da  tst r4,r4 */
    t = param_r4 == 0;
    /* 8c0611dc  mov #14,r0 */
    r0 = 0xeu;
    /* 8c0611de  bt/s 0x8c0611e6; 8c0611e0  shll8 r0 */
    r0 <<= 8;
    if (!t) {
        /* 8c0611e2  bra 0x8c0611ea; 8c0611e4  or r0,r1 */
        r1 |= r0;
    } else {
        /* 8c0611e6  not r0,r0 */
        r0 = ~r0;
        /* 8c0611e8  and r0,r1 */
        r1 &= r0;
    }
    /* 8c0611ea  rts; 8c0611ec  lds r1,fpscr */
    sh4_lds_fpscr(r1);
    return;
}
