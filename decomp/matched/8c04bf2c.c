#include "tc_rt.h"

void fn_8c04bf2c(void)
{
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, t = 0;
    r4 = sh4_r(4);
    r7 = sh4_r(7);
    (void)r4; (void)r5; (void)r6; (void)r7; (void)t;
    /* 8c04bf2c  mov.l @(0x8c04bfc8),r6 */
    r6 = 0x8c0da3b4u;
    /* 8c04bf2e  mov.w @(0x8c04bfc4),r5 */
    r5 = 0x80u;
    /* 8c04bf30  bra 0x8c04bf4c; 8c04bf32  nop */
    for (;;) {
        /* 8c04bf4c  cmp/pl r5 */
        /* 8c04bf4e  bt 0x8c04bf34 */
        if ((s32)r5 <= 0) break;
        /* 8c04bf34  mov r6,r4 */
        r4 = r6;
        /* 8c04bf36  mov.w @(8,r4),r0 */
        /* 8c04bf38  extu.w r0,r0 */
        /* 8c04bf3a  cmp/eq #2,r0 */
        t = ((u32)(s32)(s16)rd16(r6 + 8u) & 0xffffu) == 0x2u;
        /* 8c04bf3c  bf/s 0x8c04bf48; 8c04bf3e  add #-1,r5 */
        r5 -= 1u;
        if (t) {
            /* 8c04bf40  mov #1,r7 */
            r7 = 0x1u;
            /* 8c04bf42  mov r7,r0 */
            /* 8c04bf44  nop */
            /* 8c04bf46  mov.w r0,@(8,r4) */
            wr16(r4 + 8u, (u16)0x1u);
        }
        /* 8c04bf48  mov.w @(0x8c04bfc6),r3 */
        /* 8c04bf4a  add r3,r6 */
        r6 += 0x9cu;
    }
    /* 8c04bf50  rts; 8c04bf52  nop */
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7);
    return;
}
