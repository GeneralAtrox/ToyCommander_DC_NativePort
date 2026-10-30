#include "tc_rt.h"

void fn_8c0610da(void)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r15 = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r5 = sh4_r(5);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r15; (void)pr;
    /* 8c0610da  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0610dc  mov.l @(0x8c061170),r3 */
    /* 8c0610de  mov.l @(0x8c061110),r4 */
    r4 = 0x8c0fd5bcu;
    /* 8c0610e0  jsr @r3; 8c0610e2  nop */
    sh4_set_r(4, r4);
    a.r[0] = 0x8c0fd5bcu;
    a.r[1] = r5;
    r0 = tc_call(0x8c0614e0u, &a);
    r4 = sh4_r(4); r5 = sh4_r(5);
    /* 8c0610e4  mov.l @(0x8c061174),r2 */
    /* 8c0610e6  jsr @r2; 8c0610e8  nop */
    a.r[0] = r4;
    a.r[1] = r5;
    r0 = tc_call(0x8c0615c0u, &a);
    r5 = sh4_r(5);
    /* 8c0610ea  mov.l @(0x8c061170),r3 */
    /* 8c0610ec  mov.l @(0x8c061178),r4 */
    r4 = 0x8c0fd58cu;
    /* 8c0610ee  jsr @r3; 8c0610f0  nop */
    sh4_set_r(4, r4);
    a.r[0] = 0x8c0fd58cu;
    a.r[1] = r5;
    r0 = tc_call(0x8c0614e0u, &a);
    r4 = sh4_r(4); r5 = sh4_r(5);
    /* 8c0610f2  bra 0x8c060e20; 8c0610f4  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    a.r[0] = r4;
    a.r[1] = r5;
    r0 = tc_call(0x8c060e20u, &a);
    return;
}
