#include "tc_rt.h"

void fn_8c07556c(void)
{
    u32 r4;
    u32 r2;
    u32 r3;
    u32 r14;

    /* mov.l 0x8c075744,r4 ; r4 = &global_8c1128a8 */
    r4 = 0x8c1128a8u;
    /* mov.l 0x8c075758,r2 ; r2 = 0x8c0fce14 */
    r2 = 0x8c0fce14u;
    /* mov.l @r4,r3 */
    r3 = rd32(r4);
    /* mov.l r14,@r3 */
    wr32(r3, sh4_r(14));
    /* mov r2,r3 (r3 is dead after this point) */
    /* mov.l @r2,r14 */
    r14 = rd32(r2);
    sh4_set_r(14, r14);
    /* rts; _mov.l r2,@r4 (delay slot runs before the return) */
    wr32(r4, r2);
}
