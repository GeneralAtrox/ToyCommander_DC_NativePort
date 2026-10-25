#include "tc_rt.h"

u32 fn_8c097160(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r5 = 0, r15 = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r5; (void)r15; (void)pr;
    /* 8c097160  mov.l @(0x8c0971c4),r2 */
    /* 8c097162  mov #0,r3 */
    r3 = 0x0u;
    /* 8c097164  mov.l @(0x8c0971c8),r1 */
    /* 8c097166  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c097168  mov.l r3,@r2 */
    wr32(0x8c11546cu, 0x0u);
    /* 8c09716a  mov.l @(0x8c0971cc),r2 */
    /* 8c09716c  mov.l r3,@r1 */
    wr32(0x8c115470u, 0x0u);
    /* 8c09716e  jsr @r2; 8c097170  mov r3,r5 */
    r5 = r3;
    r0 = tc_call(0x8c0b30eau, &a);
    /* 8c097172  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c097174  mov.l @(0x8c0971d0),r2 */
    /* 8c097176  mov #-32,r3 */
    /* 8c097178  mov.l @(0x8c0971d4),r1 */
    r1 = 0x8c0b0224u;
    /* 8c09717a  and r3,r2 */
    r2 = 0x8c114c60u;
    /* 8c09717c  rts; 8c09717e  mov.l r2,@r1 */
    wr32(r1, r2);
    return r0;
}
