#include "tc_rt.h"

void fn_8c03583c(s32 param_1)
{
    u32 r0 = 0, r3 = 0, r5 = 0, r6 = 0;
    r5 = sh4_r(5);
    r6 = sh4_r(6);
    (void)r0; (void)r3; (void)r5; (void)r6;
    /* 8c03583c  mov #100,r0 */
    /* 8c03583e  mov.l @(r0,r4),r0 */
    /* 8c035840  tst #0x20,r0 */
    /* 8c035842  bt 0x8c035866 */
    if ((rd32((u32)param_1 + 0x64u) & 0x20u) != 0) {
        /* 8c035844  mov.w @(0x8c03586a),r0 */
        /* 8c035846  mov #4,r6 */
        r6 = 0x4u;
        /* 8c035848  mov.l @(r0,r4),r5 */
        r5 = rd32((u32)param_1 + 0x108u);
        /* 8c03584a  mov.w @(0x8c035870),r0 */
        /* 8c03584c  mov.l @(r0,r4),r3 */
        /* 8c03584e  tst r6,r3 */
        /* 8c035850  bt 0x8c03585c */
        if ((rd32((u32)param_1 + 0x258u) & 0x4u) != 0) {
            /* 8c035852  mov.w @(0x8c035872),r0 */
            r0 = 0x114u;
            /* 8c035854  mov.l @(r0,r5),r3 */
            /* 8c035856  or r6,r3 */
            r3 = rd32(r5 + 0x114u) | r6;
            /* 8c035858  bra 0x8c035866; 8c03585a  mov.l r3,@(r0,r5) */
            wr32(r0 + r5, r3);
        } else {
            /* 8c03585c  mov.w @(0x8c035872),r0 */
            /* 8c03585e  mov #-5,r3 */
            /* 8c035860  mov.l @(r0,r5),r2 */
            /* 8c035862  and r3,r2 */
            /* 8c035864  mov.l r2,@(r0,r5) */
            wr32(r5 + 0x114u, (rd32(r5 + 0x114u) & 0xfffffffbu));
        }
    }
    /* 8c035866  rts; 8c035868  nop */
    sh4_set_r(5, r5); sh4_set_r(6, r6);
    return;
}
