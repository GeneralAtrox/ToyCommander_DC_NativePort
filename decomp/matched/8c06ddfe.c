#include "tc_rt.h"

u32 fn_8c06ddfe(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 base;
    u32 r3;

    (void)param_5;

    /* tst r4,r4 ; bf */
    if (param_1 == 0) {
        return (u32)(s32)-2;
    }

    base = (u32)param_1;

    /* mov.b @(0x7,r0),r0 ; tst #0x80,r0 ; bf */
    if ((rd8(base + 0x7u) & 0x80u) == 0u) {
        return (u32)(s32)-1;
    }

    /* mov.w @(0x10,r4) -> mov.l r0,@r5 */
    wr32(param_2, (u32)(s32)(s16)rd16(base + 0x10u));
    /* mov.w @(0x12,r4) -> mov.l r0,@r6 */
    wr32(param_3, (u32)(s32)(s16)rd16(base + 0x12u));
    /* mov.w @(0x14,r4) -> mov.l r0,@r7 */
    wr32(param_4, (u32)(s32)(s16)rd16(base + 0x14u));

    /* mov.l @r15,r3 ; mov.w @(0x16,r4),r0 ; mov.l r0,@r3 */
    r3 = rd32(0x8cffe000u);
    wr32(r3, (u32)(s32)(s16)rd16(base + 0x16u));

    /* mov #0x0,r0 ; rts */
    return 0u;
}
