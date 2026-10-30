#include "tc_rt.h"

u32 fn_8c020afc(s32 param_1)
{
    u32 r0 = 0, r4 = 0;
    r4 = (u32)param_1;
    (void)r0; (void)r4;
    /* 8c020afc  tst r4,r4 */
    /* 8c020afe  bt 0x8c020b2a */
    if (r4 != 0) {
        /* 8c020b00  mov r4,r0 */
        /* 8c020b02  nop */
        /* 8c020b04  cmp/eq #-1,r0 */
        /* 8c020b06  bf 0x8c020b0c */
        if (r4 == 0xffffffffu) {
            /* 8c020b08  mov.l @(0x8c020bd0),r3 */
            /* 8c020b0a  mov.l @r3,r4 */
            r4 = rd32(0x8c0a72bcu);
        }
        /* 8c020b0c  mov.l @(0x8c020bd4),r2 */
        /* 8c020b0e  add #-1,r4 */
        r4 -= 1u;
        /* 8c020b10  mov.w @(0x8c020bc6),r1 */
        /* 8c020b12  shll2 r4 */
        r4 <<= 2;
        /* 8c020b14  mov.l @r2,r0 */
        /* 8c020b16  mov.l @(r0,r1),r0 */
        /* 8c020b18  mov.l @(r0,r4),r4 */
        /* 8c020b1a  mov.w @(0x8c020bc8),r0 */
        /* 8c020b1c  mov.l @(r0,r4),r4 */
        r4 = rd32(rd32(rd32(rd32(0x8c0c78a0u) + 0x1c8u) + r4) + 0x10cu);
        /* 8c020b1e  mov #112,r0 */
        /* 8c020b20  mov.l @(r0,r4),r0 */
        r0 = rd32(r4 + 0x70u);
        /* 8c020b22  tst #0x02,r0 */
        /* 8c020b24  bt 0x8c020b2a */
        if ((r0 & 0x02u) != 0) {
            /* 8c020b26  rts; 8c020b28  mov #1,r0 */
            r0 = 0x1u;
            sh4_set_r(4, r4);
            return r0;
        }
    }
    /* 8c020b2a  mov #0,r0 */
    r0 = 0x0u;
    /* 8c020b2c  rts; 8c020b2e  nop */
    sh4_set_r(4, r4);
    return r0;
}
