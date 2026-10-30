#include "tc_rt.h"

u32 fn_8c08ef84(u32 param_1, u32 param_2)
{
    u32 r0 = 0, r3 = 0, r6 = 0;
    (void)r0; (void)r3; (void)r6;
    /* 8c08ef84  mov.b @r5+,r6 */
    r6 = (u32)(s32)(s8)rd8(param_2);
    param_2 += 1u;
    /* 8c08ef86  mov #127,r3 */
    /* 8c08ef88  extu.b r6,r6 */
    r6 = r6 & 0xffu;
    /* 8c08ef8a  cmp/hi r3,r6 */
    /* 8c08ef8c  bf 0x8c08ef9c */
    /* 8c08ef8e  mov.w @(0x8c08efa2),r1 */
    /* 8c08ef90  cmp/hs r1,r6 */
    /* 8c08ef92  bt 0x8c08ef9c */
    if (r6 > 0x7fu && r6 < 0xa0u) {
        /* 8c08ef94  mov.b @r5+,r3 */
        r3 = (u32)(s32)(s8)rd8(param_2);
        param_2 += 1u;
        /* 8c08ef96  shll8 r6 */
        r6 <<= 8;
        /* 8c08ef98  extu.b r3,r3 */
        r3 = r3 & 0xffu;
        /* 8c08ef9a  or r3,r6 */
        r6 |= r3;
    }
    /* 8c08ef9c  mov.l r6,@r4 */
    wr32(param_1, r6);
    /* 8c08ef9e  rts; 8c08efa0  mov r5,r0 */
    r0 = param_2;
    sh4_set_r(5, param_2);
    return r0;
}
