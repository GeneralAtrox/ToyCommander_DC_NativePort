#include "tc_rt.h"

void fn_8c07555c(void)
{
    u32 r4 = 0x8c1128a8u;          /* mov.l 0x8c075744,r4 */
    u32 r2 = 0x8c0fce10u;          /* mov.l 0x8c075754,r2 */
    u32 r3;
    u32 r14;

    r3 = rd32(r4);                 /* mov.l @r4,r3 */
    wr32(r3, sh4_r(14));           /* mov.l r14,@r3 */
    r3 = r2;                       /* mov r2,r3 */
    r14 = rd32(r2);                /* mov.l @r2,r14 */
    sh4_set_r(14, r14);
    wr32(r4, r2);                  /* rts; _mov.l r2,@r4 (delay slot) */
}
