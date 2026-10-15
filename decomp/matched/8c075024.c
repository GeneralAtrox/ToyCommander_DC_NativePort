#include "tc_rt.h"

void fn_8c075024(u32 param_1)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;

    r2 = 0x8c0fc398u;            /* mov.l 0x8c0750b0,r2 (literal = 0x8c0fc398) */
    r3 = rd32(r2);               /* mov.l @r2,r3 */
    r1 = rd32(r3 + 0x10u);       /* mov.l @(0x10,r3),r1 */
    r0 = rd32(r3 + 0x14u);       /* mov.l @(0x14,r3),r0 */
    wr32(param_1, r1);           /* mov.l r1,@r4 */
    wr32(param_1 + 0x4u, r0);    /* mov.l r0,@(0x4,r4) */
    r1 = rd32(r3 + 0x18u);       /* mov.l @(0x18,r3),r1 */
    wr32(param_1 + 0x8u, r1);    /* rts; _mov.l r1,@(0x8,r4) */
}
