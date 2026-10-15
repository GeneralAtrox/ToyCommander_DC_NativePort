#include "tc_rt.h"

void fn_8c023454(u32 param_1, u32 param_2)
{
    u32 r6;

    /* 8c023454: mov.l 0x8c023594,r6 ; r6 = &global 0x8c0a5a6c */
    r6 = 0x8c0a5a6cu;
    /* 8c023456: mov.l @r6,r0 */
    /* 8c023458: or #0x20,r0 */
    /* 8c02345a: mov.l r0,@r6 */
    wr32(r6, rd32(r6) | 0x20u);
    /* 8c02345c: mov.l 0x8c023598,r6 ; r6 = 0x8c0cabc0 */
    r6 = 0x8c0cabc0u;
    /* 8c02345e: mov.l r4,@r6 */
    wr32(r6, param_1);
    /* 8c023462 (delay slot of rts): mov.l r5,@(0x4,r6) */
    wr32(r6 + 4u, param_2);
    /* 8c023460: rts */
}
