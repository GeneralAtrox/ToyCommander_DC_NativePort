#include "tc_rt.h"

u32 fn_8c03bdca(s32 param_1)
{
    u32 r4;
    u32 r5;
    s32 r2;
    s32 r3;

    /* mov.w 0x8c03bee0,r0 (= 0x10c); mov.l @(r0,r4),r4 */
    r4 = rd32((u32)param_1 + 0x10cu);
    /* mov.w 0x8c03bee4,r0 (= 0x20c); mov.l @(r0,r4),r5 */
    r5 = rd32(r4 + 0x20cu);
    /* add #0x4,r0; mov.l @(r0,r4),r4 */
    r4 = rd32(r4 + 0x210u);
    /* mov #0x4c,r0; mov.l @(r0,r5),r5 */
    r5 = rd32(r5 + 0x4cu);
    /* mov.l @(0x1c,r4),r2 */
    r2 = (s32)rd32(r4 + 0x1cu);
    /* mov.l @r5,r3 */
    r3 = (s32)rd32(r5);
    /* cmp/ge r3,r2; movt r0; rts */
    return (r2 >= r3) ? 1u : 0u;
}
